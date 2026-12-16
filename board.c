#include "minesweeper.h"
#include <stdlib.h>

//Recursive function which calls itself for every empty cell before opening them
void cascadeOpen(int y, int x, Cell cells[HEIGHT][WIDTH]) {
  if (cells[y][x].value == 0) {
    for (int i = y-1; i <= y+1; i++) {
      for (int j = x-1; j <= x+1; j++) {
        if (i == -1 || j == -1 || i == HEIGHT || j == WIDTH) continue;
        if (cells[i][j].state == HIDDEN) {
          cells[i][j].state = OPEN;
          cascadeOpen(i, j, cells); } 
      } 
    }
  } else return;
}

// This is just for the flavor text on top
void countStates(Cell cells[HEIGHT][WIDTH], int state[3]) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      state[cells[i][j].state]++; } 
  }
}


void createBoard(Cell cells[HEIGHT][WIDTH], int starty, int startx) {
  // Zero and HIDDEN initialize everything
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      cells[i][j].state = HIDDEN;
      cells[i][j].value = 0; } 
  }

  int x, y, openingBlankCondition; 

  int mines = MINES;
  while (mines != 0) {
    y = rand() % HEIGHT;
    x = rand() % WIDTH;

    openingBlankCondition = 1;
    
    // Blank condition is true if and only if there are no mines in the neighboring cells
    for (int i = starty-1; i <= starty+1; i++) {
      for (int j = startx-1; j <= startx+1; j++) 
        if (y == i && x == j) openingBlankCondition = 0;
    }

    if ((cells[y][x].value != -1) && openingBlankCondition) {
      cells[y][x].value = -1;
      mines--;
      
      // Increases "value" of cell if mine is in its surroundings.
      for (int i = y-1; i <= y+1; i++) {
        if (i == -1 || i == HEIGHT) continue;
        for (int j = x-1; j <= x+1; j++) {
          if (j == -1 || j == WIDTH) continue;
          if (cells[i][j].value != -1) cells[i][j].value++;
        }
      }
    }
  
  } 
}
