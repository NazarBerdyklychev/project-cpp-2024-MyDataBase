// Table
#include "Table.h"

class Queries {
 public:
  static bool NameIsFree(Table, std::string);
  static bool CellExist(Table, int, std::string);

  static void GetTableCell(Table, int, std::string, std::string&);
  static void GetTableStrings(Table, int, int,
                              std::vector<std::vector<std::string>>&);
  static void PrintTableData(Table);
};