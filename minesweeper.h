#ifndef MINESWEEPER_H
#define MINESWEEPER_H

// This .h file can be changed to any value as the code written is dynamic to adjust according to it.
#define   HEIGHT      17
#define   WIDTH       35
#define   MINES       90

#define   HIDDEN       0
#define   OPEN         1
#define   FLAG         2

// ncusrses value for the colors
#define BLUE          21
#define GREEN         28
#define RED          196
#define NAVY          18
#define MAROON        88
#define CYAN          51
#define GRAY         244
#define BLACK          0
#define YELLOW       220

typedef struct Cell {
  int state;
  int value; //-1 for a mine, 0 for empty.
} Cell;

void createGrid(int Y, int X, Cell cells[HEIGHT][WIDTH]);
void moveCursor(int y, int x, int key, Cell cells[HEIGHT][WIDTH]);
void createBoard(Cell cells[HEIGHT][WIDTH], int starty, int startx);
void countStates(Cell cells[HEIGHT][WIDTH], int state[3]);
void cascadeOpen(int y, int x, Cell cells[HEIGHT][WIDTH]);

int convY(int y);
int convX(int x);
int convI(int i);
int convJ(int j);

#endif
