#ifndef STRING_IO_HPP
#define STRING_IO_HPP

#include <istream>
#include "ascii-string.hpp"

namespace kayumov
{
  std::istream & getline(std::istream & in, AsciiString & str);
}

#endif
