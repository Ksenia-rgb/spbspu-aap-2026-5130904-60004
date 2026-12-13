#ifndef STRING_INPUT_HPP
#define STRING_INPUT_HPP

#include <iostream>
#include "String.hpp"

namespace serdyukov
{
  bool isSpace(char ch);
  std::istream& getline(std::istream& input, String& str, bool (*check)(char), bool& finished);
}

#endif
