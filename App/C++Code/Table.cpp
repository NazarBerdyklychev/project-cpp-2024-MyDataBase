#include "Table.h"

Column::Column(std::string name, std::string type) : name(name), type(type) {}

void Column::AddCell(std::string cell) { cells.push_back(cell); }

int Column::Height() { return cells.size(); }

std::string& Column::GetName() { return name; }
std::string& Column::GetType() { return type; }
std::vector<std::string>& Column::GetCells() { return cells; }


Table::Table() {}
Table::Table(std::string name) : name(name) {}

void Table::AddColumn(Column column) { columns.push_back(column); }

int Table::Height() {
  if (columns.size() == 0) {
    return 0;
  }
  return columns[0].Height();
}
std::string& Table::GetName() { return name; }
std::vector<Column>& Table::GetColumns() { return columns; }