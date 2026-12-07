#ifndef READ_LINE_HPP
#define READ_LINE_HPP

#include "string.hpp"
#include <istream>

namespace dorofeev {
  using IsDelimiter = bool (*)(char);

  bool isSpaceDelimiter(char c);

  bool isLineDelimiter(char c);

  std::istream &getline(std::istream &in, String &str, IsDelimiter isDelim);

  std::istream &getline(std::istream &in, String &str);

  std::istream &readWord(std::istream &in, String &word, IsDelimiter isDelim);
}

#endif
