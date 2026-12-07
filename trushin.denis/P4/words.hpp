#ifndef WORDS_HPP
#define WORDS_HPP
#include <cstddef>
#include "ascii-string.hpp"
namespace trushin
{
  AsciiString* appendWord(AsciiString* words, size_t count, AsciiString&& word);
}
#endif
