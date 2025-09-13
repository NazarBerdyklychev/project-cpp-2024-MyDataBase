#include <filesystem>
#include <fstream>

// Other
#include "Subsidiary.h"

// Table
#include "Table.h"

class WorkWithStorage {
 private:
  static std::string dir_name;

 public:
  static bool CreateStorage();
  static int GetTableFromFile(Table&);
  static int RewriteFile(Table);
  static void DelFile(Table);
};