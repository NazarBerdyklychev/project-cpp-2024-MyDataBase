#include "Queries.h"

// Other
#include "Subsidiary.h"

bool Queries::NameIsFree(Table table, std::string name) {
  for (Column column : table.GetColumns()) {
    if (column.GetName() == name) {
      return false;
    }
  }
  return true;
}

bool Queries::CellExist(Table table, int ind, std::string name) {
  return !(ind < 1 || table.Height() < ind || NameIsFree(table, name));
}

void Queries::GetTableCell(Table table, int ind, std::string name,
                           std::string& value) {
  for (Column column : table.GetColumns()) {
    if (column.GetName() == name) {
      value = column.GetCells()[ind - 1];
      break;
    }
  }
}

void Queries::GetTableStrings(
    Table table, int start, int end,
    std::vector<std::vector<std::string>>& table_segment) {
  for (int line = start; line <= end; ++line) {
    for (int column_num = 0; column_num < table.GetColumns().size();
         ++column_num) {
      table_segment[line - start][column_num] =
          table.GetColumns()[column_num].GetCells()[line - 1];
    }
  }
}

void Queries::PrintTableData(Table table) {
  printw("%s", "Do you want to get (1)a segment of lines or (2)a cell?\n");

  int i;
  scanw("%d", &i);

  wclear(stdscr);
  wrefresh(stdscr);

  if (i == 1) {
    while (true) {
      printw("%s",
             "Enter two numbers, start and end of the segment with the "
             "line numbers you want to receive (each on a new line)\n");
      int start, end;
      scanw("%d", &start);
      scanw("%d", &end);

      wclear(stdscr);
      wrefresh(stdscr);

      if (0 >= start || start > end || end > table.Height()) {
        printw("%s", "Incorrect values ​​entered\n");
        printw("%s", "Enter (0)to complete the action (1)to try again\n");

        scanw("%d", &i);

        wclear(stdscr);
        wrefresh(stdscr);

        if (i == 0) {
          break;
        }
        continue;
      }

      for (int line = start; line <= end; ++line) {
        printw("%d", line);
        printw("%s", " line:\n");
        for (Column column : table.GetColumns()) {
          printw("%s", column.GetName().c_str());
          printw("%s", ": ");
          printw("%s", column.GetCells()[line - 1].c_str());
          printw("%s", "\t");
        }
        printw("%s", "\n");
      }
      printw("%s", "\n");

      break;
    }
  } else {
    while (true) {
      printw("%s",
             "Enter the number of wanted line and name of wanted column\n");
      int ind;
      scanw("%d", &ind);

      std::string name;
      Subsidiary::GetString(name);

      wclear(stdscr);
      wrefresh(stdscr);

      if (!CellExist(table, ind, name)) {
        printw("%s", "There is no cell with this number or name\n");
        printw("%s", "Enter (0)to complete the action (1)to try again\n");

        scanw("%d", &i);

        wclear(stdscr);
        wrefresh(stdscr);

        if (i == 0) {
          break;
        }
        continue;
      }
      std::string value;
      GetTableCell(table, ind, name, value);
      printw("%s", value.c_str());
      printw("%s", "\n\n");
      break;
    }
  }
}