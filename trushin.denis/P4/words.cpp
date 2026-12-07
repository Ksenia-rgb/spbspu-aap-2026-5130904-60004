#include "words.hpp"
#include <utility>
namespace trushin
{
  AsciiString* appendWord(AsciiString* words, size_t count, AsciiString&& word)
  {
    AsciiString* const fresh = new AsciiString[count + 1];
    for (size_t i = 0; i < count; ++i)
    {
      fresh[i] = std::move(words[i]);
    }
    fresh[count] = std::move(word);
    delete[] words;
    return fresh;
  }
}
