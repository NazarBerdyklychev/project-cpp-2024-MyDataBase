// Interface
#include "Interface.h"

// Queries
#include "Queries.h"

// Orders
#include "Orders.h"

int main() {
  Table table;

  int what_to_do = -1;
  bool flag = false;

  Orders::CreateStorage();

  initscr();

  while (what_to_do != 1) {
    Interface::Menu1Part();
    if (flag) {
      Interface::Menu2Part();
    }

    scanw("%d", &what_to_do);

    wclear(stdscr);
    wrefresh(stdscr);

    switch (what_to_do) {
      case 1:
        break;

      case 2:
        flag = true;
        if (Orders::InitTable(table)) {
          what_to_do = -1;
          flag = false;
        }
        break;

      case 3:
        Queries::PrintTableData(table);
        break;

      case 4:
        Orders::SortTable(table);
        break;

      case 5:
        if (Orders::AddLine(table)) {
          what_to_do = -1;
          break;
        }
        flag = true;
        break;

      case 6:
        Orders::ChangeCell(table);
        break;

      case 7:
        Orders::DelLine(table);
        break;

      case 8:
        Orders::DelTable(table);
        flag = false;
        break;

      default:
        printw("%d", what_to_do);
        printw("%s", " is undefined, try again\n");
        what_to_do = -1;
        break;
    }
  }

  endwin();
}