#include "minesweeper.h"
#include <ncurses.h>

// Conversion functions, to convert (Y,X) in ncurses cell coordinate
// to (I,J) as array coordinates.
int convY(int y) { return (2*y+4); }
int convX(int x) { return (2*x+1); }
int convI(int i) { return ((i-4)/2); }
int convJ(int j) { return ((j-1)/2); }

// Just opens all the mines like it happens in regular minesweeper
static int gameOver(int y, int x, Cell cells[HEIGHT][WIDTH]) {
 if (cells[y][x].value == -1) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) 
      if (cells[i][j].value == -1) cells[i][j].state = OPEN;
    } }
}


void createGrid(int Y, int X, Cell cells[HEIGHT][WIDTH]) {
  { 
    mvprintw(0,0, "<< MINESWEEPER >> GRID: %2d x %2d, MINES: %3d", WIDTH, HEIGHT, MINES);
    int state[3] = { 0 };
    countStates(cells, state);
    mvprintw(1,0, "COVERED: %3d     UNCOVERED      : %3d", state[HIDDEN]+state[FLAG], state[OPEN]);
    mvprintw(2,0, "FLAGGED: %3d     REMAINING MINES: %3d", state[FLAG], MINES - state[FLAG]);
    int j = 0;
    for (; j <= (WIDTH*2)-1; j += 2) { mvprintw(3, j, "+-"); mvprintw(HEIGHT*2+3, j, "+-"); }
    mvaddch(3, j, '+'); mvaddch(HEIGHT*2+3, j, '+'); 
    for (int k = 4; k <= (HEIGHT*2)+2; k++) { mvprintw(k, 0, "|"); mvprintw(k, WIDTH*2, "|");}
  }

  for (int i = 0; i < HEIGHT; i++) {
      for (int j = 0; j < WIDTH; j++) {
        switch (cells[i][j].state) {
          case HIDDEN:
            if (!has_colors()) mvaddch(convY(i), convX(j), '~'); //No color terminal support.
            else {
              attron(COLOR_PAIR(9));
              mvaddch(convY(i), convX(j), ' ');
              attroff(COLOR_PAIR(9));
            }
            break;
          case FLAG:
            if (!has_colors()) mvaddch(convY(i), convX(j), 'F');
            else {
              attron(COLOR_PAIR(11));
              mvaddch(convY(i), convX(j), 'F');
              attroff(COLOR_PAIR(11));
            }
            break;
          case OPEN:
            if (cells[i][j].value > 0 ) {
              if (!has_colors()) mvprintw(convY(i), convX(j), "%d", cells[i][j].value);
              else {
                attron(COLOR_PAIR(cells[i][j].value));  // Written in such a way so that the
                mvprintw(convY(i), convX(j), "%d", cells[i][j].value); //  color pair value is the same as the value
                attroff(COLOR_PAIR(cells[i][j].value)); // of the cell itself!
              }
            } else if (cells[i][j].value == 0)
                mvaddch(convY(i), convX(j), ' ');
            else {
              if (!has_colors()) mvaddch(convY(i), convX(j), '*');
              else {
                attron(COLOR_PAIR(10));
                mvaddch(convY(i), convX(j), '*');
                attroff(COLOR_PAIR(10));
              }
            }
            break;
        }
    }
  }
  mvprintw(HEIGHT*2+5, 0, "Arrow keys or HJKL to move, G to uncover tile and F to flag.");

  move(Y, X);
  refresh();
}


void moveCursor(int y, int x, int key, Cell cells[HEIGHT][WIDTH]) {
  switch (key) {
    case KEY_RIGHT:
    case 'l':
      x += 2;
      if (x > 2*WIDTH) x -= 2;
      break;
    case KEY_LEFT:
    case 'h':
      x -= 2;
      if (x < 0) x += 2;
      break;
    case KEY_UP:
    case 'k':
      y -= 2;
      if (y < 4) y += 2;
      break;
    case KEY_DOWN:
    case 'j':
      y += 2;
      if (y > 2 + 2*HEIGHT) y -= 2;
      break;
    case KEY_ENTER:
    case 'g':
      cells[convI(y)][convJ(x)].state = OPEN;
      cascadeOpen(convI(y), convJ(x), cells); // runs check for both functions
      gameOver(convI(y), convJ(x), cells);
      break;
    case 'f':
      if (cells[convI(y)][convJ(x)].state == OPEN) 
        break;
      else if (cells[convI(y)][convJ(x)].state == FLAG) {
        cells[convI(y)][convJ(x)].state = HIDDEN;
        break;
      } else {
        cells[convI(y)][convJ(x)].state = FLAG;
        break;
      }
  }

  move(y,x);
  refresh();
}
