#include <ncurses.h>
#include <time.h>
#include <stdlib.h>
#include "minesweeper.h"

// 8 * 10 field (y*x) with 10 mines


int main(void) {
  initscr();
  keypad(stdscr, TRUE);
  noecho();
  clear();
  refresh();
  
  if (has_colors()) {
    start_color();
    use_default_colors();
    init_pair(1, BLUE, -1);
    init_pair(2, GREEN, -1);
    init_pair(3, RED, -1);
    init_pair(4, NAVY, -1);
    init_pair(5, MAROON, -1);
    init_pair(6, CYAN, -1);
    init_pair(7, BLACK, -1);
    init_pair(8, GRAY, -1);
    init_pair(9, -1, GRAY);
    init_pair(10, BLACK, RED);
    init_pair(11, RED, YELLOW);
  }

  srand(time(NULL));

  Cell cells[HEIGHT][WIDTH] = { 0 };
  
  /* Grid starts from y=3, editable stuff starts from y=4, and odd x's*/
  int x, y;
  x = 1; y = 4;
  move(y, x);
  int key = 0;
  
  // Shenanigans to get the first cell to make it a empty tile, definitely could've been done in a better way.
  while ((key != 'q') && (key != 'g')) {
    getyx(stdscr, y, x);
    createGrid(y, x, cells);
    key = getch();
    moveCursor(y, x, key, cells);
  }
  
  if (key == 'q') {
    endwin();
    return 0;
  } else {
    getyx(stdscr, y, x);  // Finally gets the opening X and Y
    createBoard(cells, convI(y), convJ(x));
    moveCursor(y, x, 'g', cells);
    refresh();
  }

  while (key != 'q') {
    getyx(stdscr, y, x);
    createGrid(y, x, cells);
    key = getch();
    moveCursor(y, x, key, cells);
  }

  endwin();
  return 0;
}


