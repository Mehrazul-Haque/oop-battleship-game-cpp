#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <limits>
#include <cctype>
#include <iomanip>
#include <sstream>
#include "battleship.h"

// Color definitions
#define COLOR_TITLE "\033[1;36m"      // Cyan
#define COLOR_BOARD "\033[1;34m"      // Blue
#define COLOR_HIT "\033[1;32m"        // Green
#define COLOR_MISS "\033[1;31m"       // Red
#define COLOR_SUNK "\033[1;33m"       // Yellow
#define COLOR_PROMPT "\033[1;35m"     // Magenta
#define COLOR_STATUS "\033[1;37m"     // White
#define COLOR_WARNING "\033[1;33m"    // Yellow
#define COLOR_SUCCESS "\033[1;32m"    // Green
#define COLOR_FAILURE "\033[1;31m"    // Red
#define COLOR_RESET "\033[0m"         // Reset

BattleshipGame::BattleshipGame() : targets(0) {
    grid.resize(GRID_SIZE, std::vector<char>(GRID_SIZE, '.'));
    placeComputerShips();
}

bool BattleshipGame::isValidInput(const std::string& input) const {
    if (input.empty()) return false;
    if (input.size() == 1 && (toupper(input[0]) == 'Q')) return true;
    if (input.size() < 2) return false;
    
    char col = toupper(input[0]);
    if (col < 'A' || col > 'H') return false;
    
    try {
        size_t pos;
        int row = std::stoi(input.substr(1), &pos);
        if (pos != input.size() - 1) return false;
        return (row >= 1 && row <= GRID_SIZE);
    } catch (...) {
        return false;
    }
}

bool BattleshipGame::canPlaceShip(int x, int y, int length, bool horizontal) const {
    if (x < 0 || y < 0) return false;
    if (horizontal) {
        if (y + length > GRID_SIZE) return false;
        for (int i = 0; i < length; ++i) {
            if (grid[x][y + i] != '.') return false;
        }
    } else {
        if (x + length > GRID_SIZE) return false;
        for (int i = 0; i < length; ++i) {
            if (grid[x + i][y] != '.') return false;
        }
    }
    return true;
}

void BattleshipGame::placeShip(int x, int y, int length, bool horizontal) {
    Ship ship;
    ship.size = length;
    
    if (horizontal) {
        for (int i = 0; i < length; ++i) {
            grid[x][y + i] = 'S';
            ship.positions.insert({x, y + i});
        }
    } else {
        for (int i = 0; i < length; ++i) {
            grid[x + i][y] = 'S';
            ship.positions.insert({x + i, y});
        }
    }
    ships.push_back(ship);
}

void BattleshipGame::placeComputerShips() {
    srand(static_cast<unsigned>(time(nullptr)));
    const int MAX_ATTEMPTS = 1000;

    for (int size : shipSizes) {
        bool placed = false;
        int attempts = 0;
        
        while (!placed && attempts < MAX_ATTEMPTS) {
            attempts++;
            int x = rand() % GRID_SIZE;
            int y = rand() % GRID_SIZE;
            bool horizontal = rand() % 2;

            if (canPlaceShip(x, y, size, horizontal)) {
                placeShip(x, y, size, horizontal);
                placed = true;
            }
        }

        if (!placed) {
            std::cerr << "Failed to place all ships after maximum attempts. Restarting placement...\n";
            grid = std::vector<std::vector<char>>(GRID_SIZE, std::vector<char>(GRID_SIZE, '.'));
            ships.clear();
            placeComputerShips();
            return;
        }
    }
}

void BattleshipGame::displayGrid() const {
    // Set blue color for board
    std::cout << "\033[1;34m"; // Bright blue
    std::cout << "\n        A     B     C     D     E     F     G     H\n";
    std::cout << "     +-----+-----+-----+-----+-----+-----+-----+-----+\n";
    
    for (int i = 0; i < GRID_SIZE; ++i) {
        std::cout << " " << i+1 << "   |";
        
        for (int j = 0; j < GRID_SIZE; ++j) {
            std::pair<int, int> pos = {i, j};
            bool isSunk = false;
            
            for (size_t k = 0; k < ships.size(); ++k) {
                if (sunkShips.count(k) && ships[k].positions.count(pos)) {
                    isSunk = true;
                    break;
                }
            }
            
            char displayChar;
            if (isSunk) {
                std::cout << "\033[1;31m"; // Red for sunk ships
                displayChar = 'X';
            } else if (hits.count(pos)) {
                std::cout << "\033[1;32m"; // Green for hits
                displayChar = 'H';
            } else if (misses.count(pos)) {
                std::cout << "\033[1;31m"; // Red for misses
                displayChar = 'M';
            } else {
                std::cout << "\033[1;34m"; // Blue for empty
                displayChar = '.';
            }
            
            std::cout << "  " << displayChar << "  \033[1;34m|";
        }
        
        std::cout << "\n     +-----+-----+-----+-----+-----+-----+-----+-----+\n";
    }
    std::cout << "\033[0m"; // Reset color
}

void BattleshipGame::displayShipStatus() const {
    std::cout << COLOR_STATUS;
    std::cout << "\n╔════════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                            SHIP STATUS                             ║\n";
    std::cout << "╠════════════════════════════════════════════════════════════════════╣\n";
    
    // Total ships line with fixed width
    std::cout << "║ Total ships: " << std::left << std::setw(12) << ships.size() 
              << "                                          ║\n";
    
    // Ships remaining line with fixed width
    std::cout << "║ Ships remaining: " << std::left << std::setw(7) << (ships.size() - sunkShips.size())
              << "                                           ║\n";
    
    // Count remaining ships by size
    std::map<int, int> sizeCount;
    for (size_t i = 0; i < ships.size(); ++i) {
        if (!sunkShips.count(i)) {
            sizeCount[ships[i].size]++;
        }
    }
    
    // Sizes remaining line with fixed width
    std::cout << "║ Sizes remaining: ";
    std::ostringstream sizesStream;
    bool first = true;
    for (const auto& pair : sizeCount) {
        if (!first) sizesStream << ", ";
        sizesStream << pair.first << "-unit (" << pair.second << ")";
        first = false;
    }
    
    if (sizeCount.empty()) {
        sizesStream << "None";
    }
    
    // Calculate remaining space and output
    std::string sizesStr = sizesStream.str();
    int remainingSpace = 45 - sizesStr.length(); // Adjust this value based on your box width
    std::cout << std::left << std::setw(sizesStr.length() + remainingSpace + 1) << sizesStr << "    ║\n";
    
    std::cout << "╚════════════════════════════════════════════════════════════════════╝\n";
    std::cout << COLOR_RESET;
}

bool BattleshipGame::checkWin() const {
    return sunkShips.size() == ships.size();
}

bool BattleshipGame::checkGameOver() const {
    return targets >= 35;
}

void BattleshipGame::processGuess(const std::string& input) {
    char col = toupper(input[0]);
    int row = std::stoi(input.substr(1)) - 1;
    int colIdx = col - 'A';
    
    if (row < 0 || row >= GRID_SIZE || colIdx < 0 || colIdx >= GRID_SIZE) {
        std::cout << COLOR_WARNING << "\n! Invalid coordinates !\n" << COLOR_RESET;
        return;
    }
    
    std::pair<int, int> pos = {row, colIdx};

    if (hits.count(pos) || misses.count(pos)) {
        std::cout << COLOR_WARNING << "\n! Already guessed this location !\n" << COLOR_RESET;
        return;
    }

    targets++;

    if (grid[row][colIdx] == 'S') {
        hits.insert(pos);
        std::cout << COLOR_HIT;
        std::cout << "\n╔══════════════════════════╗";
        std::cout << "\n║        ██  HIT!  ██      ║";
        std::cout << "\n╚══════════════════════════╝";
        std::cout << COLOR_RESET;
        
        for (size_t i = 0; i < ships.size(); ++i) {
            if (sunkShips.count(i)) continue;
            
            bool allHit = true;
            for (const auto& shipPos : ships[i].positions) {
                if (!hits.count(shipPos)) {
                    allHit = false;
                    break;
                }
            }
            
            if (allHit) {
                sunkShips.insert(i);
                std::cout << COLOR_SUNK;
                std::cout << "\n╔════════════════════════════════╗";
                std::cout << "\n║      SUNK " << ships[i].size << "-UNIT SHIP!   ██    ║";
                std::cout << "\n╚════════════════════════════════╝";
                std::cout << COLOR_RESET;
            }
        }
    } else {
        misses.insert(pos);
        std::cout << COLOR_MISS;
        std::cout << "\n╔══════════════════════════╗";
        std::cout << "\n║       ██  MISS!  ██      ║";
        std::cout << "\n╚══════════════════════════╝";
        std::cout << COLOR_RESET;
    }
}

void BattleshipGame::play() {
    // Colorful intro
    std::cout << COLOR_TITLE;
    std::cout << "\n╔══════════════════════════════════════════╗";
    std::cout << "\n║          WELCOME TO BATTLESHIP!          ║";
    std::cout << "\n╚══════════════════════════════════════════╝";
    std::cout << COLOR_SUNK;
    std::cout << "\nThere are " << ships.size() << " ships with sizes: ";
    for (size_t i = 0; i < shipSizes.size(); ++i) {
        std::cout << shipSizes[i];
        if (i != shipSizes.size() - 1) std::cout << ", ";
    }
    std::cout << "!";
    std::cout << COLOR_PROMPT;
    std::cout << "\nYou have 35 targets to sink all ships. Good luck!";
    std::cout << COLOR_RESET;

    while (!checkWin() && !checkGameOver()) {
        displayGrid();
        displayShipStatus();
        std::cout << COLOR_STATUS;
        std::cout << "\n╔════════════════════════════════════════════════════════════════════╗";
        std::cout << "\n║                          TARGETS USED: " << std::setw(2) << targets << "/35                       ║";
        std::cout << "\n╚════════════════════════════════════════════════════════════════════╝";
        std::cout << COLOR_RESET;
        
        std::string input;
        std::cout << COLOR_PROMPT;
        std::cout << "\n\nEnter coordinates (Example: A1) or Q to quit:\n» ";
        std::cout << COLOR_RESET;
        std::cin >> input;
        
        while (!isValidInput(input)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << COLOR_WARNING;
            std::cout << "! Invalid input ! Enter coordinates like A1 to H8 or Q to quit: ";
            std::cout << COLOR_RESET;
            std::cin >> input;
        }
        
        if (toupper(input[0]) == 'Q') {
            std::cout << COLOR_WARNING << "\nQuitting game...\n" << COLOR_RESET;
            return;
        }
        
        processGuess(input);
    }
    
    displayGrid();
    if (checkWin()) {
        std::cout << COLOR_SUCCESS;
        std::cout << "\n╔═══════════════════════════════════════════════╗";
        std::cout << "\n║          CONGRATULATIONS!                     ║";
        std::cout << "\n║   You've sunk all " << std::setw(2) << ships.size() << "ships in " << std::setw(2) << targets 
                  << " targets!      ║";
        std::cout << "\n╚═══════════════════════════════════════════════╝\n";
        std::cout << COLOR_RESET;
    } else {
        std::cout << COLOR_FAILURE;
        std::cout << "\n╔═══════════════════════════════════════════════╗";
        std::cout << "\n║             GAME OVER!                        ║";
        std::cout << "\n║   You've used all 35 targets but didn't       ║";
        std::cout << "\n║     sink all " << std::setw(2) << ships.size() << "ships. Better luck next time!  ║";
        std::cout << "\n╚═══════════════════════════════════════════════╝\n";
        std::cout << COLOR_RESET;
    }
}