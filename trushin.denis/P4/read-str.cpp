#include "read-str.hpp"
#include <cctype>
#include <new>
#include <utility>
#include "words.hpp"
namespace trushin
{
  char* readStr(std::istream& in, size_t& length)
  {
    length = 0;
    const size_t v1 = 10;
    size_t v = v1;
    char c = 0;
    char* str = new char[v]{};
    while (in.get(c) && c != '\n')
    {
      if (length + 1 == v)
      {
        try
        {
          char* const str1 = new char[v * 2]{};
          for (size_t i = 0; i < length; ++i)
          {
            str1[i] = str[i];
          }
          delete[] str;
          str = str1;
          v = v * 2;
        }
        catch (const std::bad_alloc&)
        {
          delete[] str;
          throw;
        }
      }
      str[length] = c;
      ++length;
    }
    str[length] = '\0';
    return str;
  }

  std::istream& readStr(std::istream& in, AsciiString& str)
  {
    str.clear();
    char c = 0;
    while (in.get(c) && c != '\n')
    {
      str.pushBack(c);
    }
    return in;
  }

  AsciiString* readWords(std::istream& in, size_t& count, int (*separator)(int))
  {
    count = 0;
    AsciiString* words = nullptr;
    AsciiString word;
    char c = 0;
    try
    {
      while (in.get(c) && c != '\n')
      {
        if (separator(static_cast< unsigned char >(c)) != 0)
        {
          if (!word.empty())
          {
            words = appendWord(words, count, std::move(word));
            ++count;
            word = AsciiString();
          }
        }
        else
        {
          word.pushBack(c);
        }
      }
      if (!word.empty())
      {
        words = appendWord(words, count, std::move(word));
        ++count;
      }
    }
    catch (...)
    {
      delete[] words;
      throw;
    }
    return words;
  }

  int isSpace(int c) noexcept
  {
    return std::isspace(c);
  }
}
