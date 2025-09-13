#include "Subsidiary.h"

std::string Subsidiary::GetUserName() {
  char username[1024];
  getlogin_r(username, sizeof(username) - 1);
  return static_cast<std::string>(username);
}

void Subsidiary::GetString(std::string& name) {
  char s[256];
  scanw("%s", s);
  name = s;
}

bool Subsidiary::IsType(std::string type) {
  if (type != "bool" && type != "int" && type != "string" && type != "char" &&
      type != "Datetime") {
    return false;
  }
  return true;
}

bool Subsidiary::TypeCheck(std::string type, std::string value) {
  if (type == "bool") {
    if (value == "false" || value == "true") {
      return true;
    }
  } else if (type == "int") {
    for (char c : value) {
      if (c != '0' && c != '1' && c != '2' && c != '3' && c != '4' &&
          c != '5' && c != '6' && c != '7' && c != '8' && c != '9') {
        return false;
      }
    }
    return value[0] != '0';
  } else if (type == "string") {
    return true;
  } else if (type == "char") {
    return value.size() == 1;
  } else if (type == "Datetime") {
    int count = 0;
    for (char c : value) {
      if (c != '0' && c != '1' && c != '2' && c != '3' && c != '4' &&
          c != '5' && c != '6' && c != '7' && c != '8' && c != '9') {
        if (c != '.') {
          return false;
        };
        ++count;
      }
    }
    return count <= 5;
  }
  return false;
}

bool Subsidiary::compare_vectors(const std::vector<std::string>& first,
                                 const std::vector<std::string>& second,
                                 int ind, std::string type) {
  if (type == "int") {
    return std::stoi(first[ind]) < std::stoi(second[ind]);
  }
  return first[ind] < second[ind];
}