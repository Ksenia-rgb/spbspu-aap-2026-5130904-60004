#include "read-words.hpp"
#include <utility>

namespace dorofeev {
  String *readWords(std::istream &in, IsDelimiter isDelim, std::size_t &count)
  {
    count = 0;
    std::size_t capacity = 16;
    String *words = new String[capacity];
    String currentWord;

    while (readWord(in, currentWord, isDelim)) {
      if (count >= capacity) {
        std::size_t newCapacity = capacity * 2;
        String *newWords = new String[newCapacity];
        for (std::size_t i = 0; i < count; ++i) {
          newWords[i] = std::move(words[i]);
        }
        delete[] words;
        words = newWords;
        capacity = newCapacity;
      }
      words[count] = std::move(currentWord);
      ++count;
    }
    return words;
  }
}
