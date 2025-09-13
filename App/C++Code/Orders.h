// Storage
#include "WorkWithStorage.h"


class Orders {
 public:
  static bool CreateStorage();
  static bool InitTable(Table&);
  static int AddLine(Table&);
  static void DelLine(Table&);
  static void DelTable(Table&);
  static void ChangeCell(Table&);
  static void SortTable(Table&);
};