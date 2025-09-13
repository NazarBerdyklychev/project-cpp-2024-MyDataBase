#include "WorkWithStorage.h"

std::string WorkWithStorage::dir_name = "MyDatabaseStorage";

bool WorkWithStorage::CreateStorage() {
  char username[1024];
  getlogin_r(username, sizeof(username) - 1);

  return std::filesystem::create_directory(
      "/home/" + Subsidiary::GetUserName() + '/' + dir_name);
}

int WorkWithStorage::GetTableFromFile(Table& table) {
  std::ifstream read("/home/" + Subsidiary::GetUserName() + '/' + dir_name +
                     '/' + table.GetName());

  if (read.is_open()) {
    std::string name;
    std::string type;

    while (std::getline(read, name) && std::getline(read, type)) {
      Column column(name, type);

      std::string cell;
      while (std::getline(read, cell) && !cell.empty()) {
        column.AddCell(cell);
      }
      table.AddColumn(column);
    }
  } else {
    return 1;
  }
  read.close();
  return 0;
}

int WorkWithStorage::RewriteFile(Table table) {
  std::ofstream write("/home/" + Subsidiary::GetUserName() + '/' + dir_name +
                      '/' + table.GetName());

  if (write.is_open()) {
    for (Column column : table.GetColumns()) {
      write << column.GetName() << '\n';
      write << column.GetType() << '\n';

      for (std::string cell : column.GetCells()) {
        write << cell << '\n';
      }

      write << '\n';
    }
  } else {
    return 1;
  }
  write.close();
  return 0;
}

void WorkWithStorage::DelFile(Table table) {
  std::filesystem::remove_all(("/home/" + Subsidiary::GetUserName() + '/' +
                               dir_name + '/' + table.GetName())
                                  .c_str());
}