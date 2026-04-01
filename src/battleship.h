#ifndef BATTLESHIP_H
#define BATTLESHIP_H

#include <vector>
#include <utility>
#include <string>
#include <map>
#include <set>

const int GRID_SIZE = 8;

struct Ship {
    int size;
    std::set<std::pair<int, int>> positions;
};

class BattleshipGame {
public:
    BattleshipGame();
    void play();

private:
    void placeComputerShips();
    void displayGrid() const;
    void displayShipStatus() const;
    bool isValidInput(const std::string& input) const;
    void processGuess(const std::string& input);
    bool checkWin() const;
    bool checkGameOver() const;  // New function
    bool canPlaceShip(int x, int y, int length, bool horizontal) const;
    void placeShip(int x, int y, int length, bool horizontal);
    
    std::vector<std::vector<char>> grid;
    std::vector<Ship> ships;
    const std::vector<int> shipSizes = {3, 3, 4, 5, 6};
    std::set<std::pair<int, int>> hits;
    std::set<std::pair<int, int>> misses;
    std::set<size_t> sunkShips;
    int targets;  // New member variable to count targets
};

#endif