#include <ncurses.h>

#include "Interface.h"

void Interface::Menu1Part() {
  printw("What do you what to do next?\n");
  printw("(1)Turn off the program\n");
  printw("(2)Initialize table\n");
}

void Interface::Menu2Part() {
  printw("(3)Get data from the table\n");
  printw("(4)Sort the table\n");
  printw("(5)Add a new line to the table\n");
  printw("(6)Сhange the data\n");
  printw("(7)Delete line\n");
  printw("(8)Delete the table\n");
}