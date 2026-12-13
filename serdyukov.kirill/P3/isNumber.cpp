#include <cstddef>
#include <cctype>
#include "isNumber.hpp"

namespace serdyukov
{
  bool isNumber(const char *cstring)
  {
    if (cstring[0] != '-' && !std::isdigit(static_cast< unsigned char >(cstring[0])))
    {
      return false;
    }
    std::size_t i = 1;
    while (cstring[i] != '\0')
    {
      if (!std::isdigit(static_cast< unsigned char >(cstring[i])))
      {
        return false;
      }
      i++;
    }
    if (cstring[0] == '-' && cstring[1] == '\0')
    {
      return false;
    }
    return true;
  }
}
