#include <ncurses.h>
#include <unistd.h>

#include <string>
#include <vector>

// Datetime
#include "Datetime.h"

class Subsidiary {
 public:
  static std::string GetUserName();
  static void GetString(std::string&);
  static bool IsType(std::string);
  static bool TypeCheck(std::string, std::string);
  static bool compare_vectors(const std::vector<std::string>&,
                              const std::vector<std::string>&, int,
                              std::string);
};