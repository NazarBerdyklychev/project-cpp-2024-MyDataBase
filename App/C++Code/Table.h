#pragma once

#include <string>
#include <vector>

class Column {
 private:
  std::string name;
  std::string type;
  std::vector<std::string> cells;

 public:
  Column(std::string, std::string);

  void AddCell(std::string);

  int Height();

  std::string& GetName();
  std::string& GetType();
  std::vector<std::string>& GetCells();
};

class Table {
 private:
  std::string name;
  std::vector<Column> columns;

 public:
  Table();
  Table(std::string);

  void AddColumn(Column);

  int Height();
  std::string& GetName();
  std::vector<Column>& GetColumns();
};