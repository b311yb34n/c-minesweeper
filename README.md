# c-minesweeper
A terminal based minesweeper written in C using ncurses.

A modular terminal-based Minesweeper implementation written in C, using the ncurses library.

## Features
- **Configurable Grid and Difficulty:** All factors, including HEIGHT, WIDTH and number of MINES can be changed according to wish in the minesweeper.h file, as the code is written to be dynamically adjustable.
- **Recursive Flood-fill:** Automatically reveals adjacent empty cells when clearing a zero mine tile using recursion.
- **Guaranteed First Safe Tile:** First opened tile is guaranteed to be a zero tile, opening with cascade.
- **Color Support:** Added colors for the mines, flags and numbers. Support is also added for terminals not able to display colors.
- **Modular Architecture:** Code is written into distinct source and header files for ui, board logic and constants, included with a Makefile.

## Project Structure
``` text
├── Makefile        # Build configuration and clean targets
├── main.c          # Entry point and main game loop
├── board.c         # Grid generation, mine placement, and flood-fill logic.
└── render.c        # Terminal display formatting and user input parsing.
└── minesweeper.h   # Constants and function headers.
```

## Build and Run
Prerequisites: gcc, make and ncurses.

Compile and Execute:
 ``` bash
git clone git@github.com:b311yb34n/c-minesweeper.git
cd c-minesweeper
make
./minesweeper
```

To remove compiled files and binaries:
``` bash
make clean
```

## Remarks
This was a nice vacation pet project of mine which helped me understand the essentials of modular programming, header files and I mainly enjoyed working with ncurses. No AI was used in any point of writing the code, as this was for fun and learning. Its absolutely not at all optimized to the fullest or the best one out there, but I'm happy with my work for now.
