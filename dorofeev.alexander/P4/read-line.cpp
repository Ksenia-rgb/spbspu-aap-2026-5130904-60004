#include "read-line.hpp"
#include <cctype>
#include <cstdio>
#include <ios>

namespace dorofeev {
  bool isSpaceDelimiter(char c)
  {
    return std::isspace(static_cast< unsigned char >(c)) != 0;
  }

  bool isLineDelimiter(char c)
  {
    return c == '\n';
  }

  std::istream &getline(std::istream &in, String &str, IsDelimiter isDelim)
  {
    str.clear();
    if (isDelim == nullptr) {
      in.setstate(std::ios_base::failbit);
      return in;
    }
    const std::ios_base::fmtflags saved = in.flags();
    in >> std::noskipws;
    bool any = false;
    char c = 0;
    while (in.get(c)) {
      any = true;
      if (isDelim(c)) {
        break;
      }
      str.pushBack(c);
    }
    in.flags(saved);
    if (!any) {
      in.setstate(std::ios_base::failbit);
    }
    return in;
  }

  std::istream &getline(std::istream &in, String &str)
  {
    return getline(in, str, &isLineDelimiter);
  }

  std::istream &readWord(std::istream &in, String &word, IsDelimiter isDelim)
  {
    word.clear();
    if (isDelim == nullptr) {
      in.setstate(std::ios_base::failbit);
      return in;
    }
    const std::ios_base::fmtflags saved = in.flags();
    in >> std::noskipws;
    int next = in.peek();
    while (next != EOF && isDelim(static_cast< char >(next))) {
      in.get();
      next = in.peek();
    }
    if (next == EOF) {
      in.flags(saved);
      in.setstate(std::ios_base::failbit);
      return in;
    }
    while (next != EOF && !isDelim(static_cast< char >(next))) {
      word.pushBack(static_cast< char >(in.get()));
      next = in.peek();
    }
    in.flags(saved);
    return in;
  }
}
