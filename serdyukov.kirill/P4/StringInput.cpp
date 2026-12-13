#include "stdexcept"
#include "StringInput.hpp"
#include "String.hpp"

namespace serdyukov
{
  bool isSpace(char ch)
  {
    if (ch == ' ')
    {
      return true;
    }
    return false;
  }
  std::istream& getline(std::istream& input, String& str, bool (*check)(char), bool& finished)
  {
    if (check == nullptr)
    {
      throw std::invalid_argument("Null function");
    }
    str.clear();

    char ch = '\0';
    while (true)
    {
      if (!(input.get(ch)))
      {
        throw std::runtime_error("Invalid input");
      }
      if (ch == '\n')
      {
        finished = true;
        if (str.size() == 0)
        {
          throw std::invalid_argument("Input is an empty string");
        }
        return input;
      }
      if (check(ch))
      {
        if (str.size() == 0)
        {
          throw std::invalid_argument("Word cant start with empty line or space or tab");
        }

        return input;
      }
      str.pushBack(ch);
    }
  }
}
