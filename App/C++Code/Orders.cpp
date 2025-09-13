#include <algorithm>

// Orders
#include "Orders.h"

// Queries
#include "Queries.h"

bool Orders::CreateStorage() { return WorkWithStorage::CreateStorage(); }

bool Orders::InitTable(Table& table) {
  printw("%s",
         "Do you want to (1)create a new table or (2)use an existing one?\n");

  int i;
  scanw("%d", &i);

  wclear(stdscr);
  wrefresh(stdscr);

  if (i == 1) {
    printw("%s", "Enter a name for the new table\n");
    std::string table_name;
    Subsidiary::GetString(table_name);
    table = Table(table_name);

    wclear(stdscr);
    wrefresh(stdscr);

    printw("%s", "Enter the number of columns\n");
    int x;
    scanw("%d", &x);

    wclear(stdscr);
    wrefresh(stdscr);

    for (int ind = 0; ind < x; ++ind) {
      printw("%s", "Write the name of the ");
      ++ind;
      printw("%d", ind);
      --ind;
      printw("%s", " column\n");

      std::string name;
      Subsidiary::GetString(name);

      wclear(stdscr);
      wrefresh(stdscr);

      if (!Queries::NameIsFree(table, name)) {
        printw("%s", "Column named <");
        printw("%s", name.c_str());
        printw("%s", "> already exists\n");
        --ind;
        continue;
      }
      ++ind;
      printw("%s", "Write the type of the ");
      printw("%d", ind);
      printw("%s", " column\n");
      --ind;

      std::string type;
      char s[16];
      scanw("%s", s);
      type = s;

      while (!Subsidiary::IsType(type)) {
        wclear(stdscr);
        wrefresh(stdscr);

        printw("%s", "<");
        printw("%s", type.c_str());
        printw("%s", "> is not a type, try again\n");

        char s[16];
        scanw("%s", s);
        type = s;
      }

      wclear(stdscr);
      wrefresh(stdscr);

      Column column(name, type);
      table.AddColumn(column);
    }

    if (!WorkWithStorage::RewriteFile(table)) {
      printw("%s", "New table created successfully\n\n");
      return 0;
    }
  } else {
    printw("%s", "Enter the name of the file in which the table\n");
    std::string name;

    char s[256];
    scanw("%s", s);
    name = s;

    table = Table(name);

    wclear(stdscr);
    wrefresh(stdscr);

    if (!WorkWithStorage::GetTableFromFile(table)) {
      printw("%s", "Table was initialized successfully\n\n");
      return 0;
    }
  }
  printw("%s", "Error\n\n");
  return 1;
}

int Orders::AddLine(Table& table) {
  printw("%s", "Enter values for each column, each on a new line\n");
  for (Column& column : table.GetColumns()) {
    while (true) {
      printw("%s", "Column <");
      printw("%s", column.GetName().c_str());
      printw("%s", "> Expected type: ");
      printw("%s", column.GetType().c_str());
      printw("%s", "\n");

      std::string value;
      Subsidiary::GetString(value);

      wclear(stdscr);
      wrefresh(stdscr);

      if (Subsidiary::TypeCheck(column.GetType(), value)) {
        column.AddCell(value);
        break;
      } else {
        printw("%s", "The entered value does not match the type, try again\n");
      }
    }
  }
  if (WorkWithStorage::RewriteFile(table)) {
    printw("%s", "Error\n\n");
    return 1;
  }
  printw("%s", "New line was added successfully\n\n");
  return 0;
}

void Orders::DelLine(Table& table) {
  if (table.Height() == 0) {
    return;
  }
  printw("%s",
         "Enter two numbers, start and end of the segment with the "
         "line numbers you want to delete (each on anew line)\n");
  int start, end;
  scanw("%d", &start);
  scanw("%d", &end);
  while (start <= 0 || end < start || end > table.Height()) {
    wclear(stdscr);
    wrefresh(stdscr);

    printw("%s", "Try again\n");
    scanw("%d", &start);
    scanw("%d", &end);
  }

  for (Column& column : table.GetColumns()) {
    column.GetCells().erase(column.GetCells().begin() + start - 1,
                            column.GetCells().begin() + end);
  }

  WorkWithStorage::RewriteFile(table);
  wclear(stdscr);
  wrefresh(stdscr);
  printw("%s", "Deleted successfully\n\n");
}

void Orders::DelTable(Table& table) {
  WorkWithStorage::DelFile(table);
  wclear(stdscr);
  wrefresh(stdscr);
  printw("%s", "Deleted successfully\n\n");
}

void Orders::ChangeCell(Table& table) {
  if (table.GetColumns().empty() || table.Height() == 0) {
    wclear(stdscr);
    wrefresh(stdscr);
    printw("%s", "Table have no cells\n\n");
    return;
  }

  int x;
  int y;

  while (true) {
    printw(
        "%s",
        "Enter the column name and row number belonging to the cell you want "
        "to change (each on a new line)\n");

    std::string name;
    Subsidiary::GetString(name);

    scanw("%d", &x);

    if (0 < x && x <= table.Height()) {
      bool flag = false;
      for (; y < static_cast<int>(table.GetColumns().size()); ++y) {
        if (table.GetColumns()[y].GetName() == name) {
          flag = true;
          break;
        }
      }
      if (flag) {
        wclear(stdscr);
        wrefresh(stdscr);
        break;
      }
    }
    wclear(stdscr);
    wrefresh(stdscr);
    printw("%s", "Entered incorrect values, try again\n");
  }

  Column& column = table.GetColumns()[y];

  while (true) {
    printw("%s", "Column <");
    printw("%s", column.GetName().c_str());
    printw("%s", "> Expected type: ");
    printw("%s", column.GetType().c_str());
    printw("%s", "\n");

    std::string value;
    Subsidiary::GetString(value);

    wclear(stdscr);
    wrefresh(stdscr);

    if (Subsidiary::TypeCheck(column.GetType(), value)) {
      column.GetCells()[x - 1] = value;
      break;
    }
    printw("%s", "The entered value does not match the type, try again\n");
  }

  WorkWithStorage::RewriteFile(table);
  wclear(stdscr);
  wrefresh(stdscr);
  printw("%s", "Changed successfully\n\n");
}

void Orders::SortTable(Table& table) {
  int ind;
  while (true) {
    bool flag = false;

    printw("%s", "Enter the name of the column by which you want to sort\n");

    std::string name;
    Subsidiary::GetString(name);

    for (int c = 0; c < table.GetColumns().size(); ++c) {
      if (table.GetColumns()[c].GetName() == name) {
        ind = c;
        flag = true;
        break;
      }
    }
    wclear(stdscr);
    wrefresh(stdscr);

    if (flag) {
      break;
    }
    printw("%s", "Entered incorrect name, try again\n");
  }

  std::vector<std::vector<std::string>> data(
      table.Height(), std::vector<std::string>(table.GetColumns().size()));

  for (int line = 0; line < table.Height(); ++line) {
    for (int c = 0; c < table.GetColumns().size(); ++c) {
      data[line][c] = table.GetColumns()[c].GetCells()[line];
    }
  }

  std::string type = table.GetColumns()[ind].GetType();

  std::sort(data.begin(), data.end(),
            [&ind, &type](const auto& first, const auto& second) {
              return Subsidiary::compare_vectors(first, second, ind, type);
            });

  for (int line = 0; line < table.Height(); ++line) {
    for (int c = 0; c < table.GetColumns().size(); ++c) {
      table.GetColumns()[c].GetCells()[line] = data[line][c];
    }
  }

  WorkWithStorage::RewriteFile(table);

  printw("%s", "Sorted successfully\n\n");
}