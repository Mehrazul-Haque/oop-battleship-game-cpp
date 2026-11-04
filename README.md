# Battleship Game – C++

Console-based Battleship game developed in C++ using object-oriented programming and STL data structures. The game features random ship placement, hit/miss tracking, ship sinking detection, and a colored terminal interface.

---

## Overview

This project is a fully functional Battleship game played in the terminal where the player attempts to sink all computer ships within a limited number of targets. The program demonstrates object-oriented design, game logic implementation, input validation, and use of C++ Standard Library containers.

---

## Features

* 8×8 game board
* Random ship placement with collision detection
* Hit, miss, and sunk ship detection
* Ship status tracking
* Win and lose conditions
* Input validation (A1 – H8)
* Colored terminal interface
* Makefile build system
* Modular code with header and source files
* Uses STL containers (`vector`, `set`, `map`)

---

## Technologies Used

* C++
* Object-Oriented Programming (OOP)
* C++ Standard Template Library (STL)
* Makefile
* Terminal/Console UI

---

## Project Structure

```
oop-battleship-game-cpp/
│
├── src/
│   ├── main.cpp
│   ├── battleship.cpp
│   └── battleship.h
│
├── Makefile
├── README.md
└── .gitignore
```

---

## How to Compile and Run

### 1. Clone the repository

```
git clone https://github.com/Mehrazul-Haque/oop-battleship-game-cpp.git
cd oop-battleship-game-cpp
```

### 2. Compile the project

```
make
```

### 3. Run the game

```
make run
```

or

```
./battleship
```

### 4. Clean build files

```
make clean
```

---

## Requirements

* g++
* make
* Linux / macOS / Windows (WSL or MinGW)

---

## Game Rules

* The board size is 8×8.
* Ships are placed randomly on the board.
* Enter coordinates like:

  ```
  A1
  C5
  H8
  ```
* You have **35 targets** to sink all ships.
* Sink all ships before targets run out to win.

---

## Concepts Demonstrated

This project demonstrates:

* Object-Oriented Programming
* Classes and encapsulation
* Data structures (`vector`, `set`, `map`)
* Algorithms (random placement, collision detection)
* Input validation
* Game loop and state management
* Modular programming with header/source files
* Build automation with Makefile

---

## Future Improvements

Possible enhancements:

* Two-player mode
* AI opponent strategy
* Score tracking system
* Save/load game
* Graphical interface
* Difficulty levels

---

## Author

Mehrazul Haque

