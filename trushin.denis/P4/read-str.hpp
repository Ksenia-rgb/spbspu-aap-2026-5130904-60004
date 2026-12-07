#ifndef READ_STR_HPP
#define READ_STR_HPP
#include <cstddef>
#include <istream>
#include "ascii-string.hpp"
namespace trushin
{
  char* readStr(std::istream& in, size_t& length);
  std::istream& readStr(std::istream& in, AsciiString& str);
  AsciiString* readWords(std::istream& in, size_t& count, int (*separator)(int));
  int isSpace(int c) noexcept;
}
#endif
