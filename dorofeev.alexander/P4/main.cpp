#include "read-words.hpp"
#include "rep-sym.hpp"
#include <iostream>
#include <memory>

int main()
{
  std::size_t wordCount = 0;

  dorofeev::String *words = dorofeev::readWords(std::cin, &dorofeev::isSpaceDelimiter, wordCount);

  if (wordCount == 0) {
    std::cerr << "Error: empty input\n";
    delete[] words;
    return 1;
  }

  for (std::size_t i = 0; i < wordCount; ++i) {
    const char *src = words[i].c_str();
    std::size_t len = words[i].size();

    char *result = new (std::nothrow) char[len + 1];
    if (!result) {
      std::cerr << "Error: not enough memory\n";
      delete[] words;
      return 1;
    }

    dorofeev::repSym(result, src);
    std::cout << result << "\n";
    delete[] result;
  }
  delete[] words;
  return 0;
}
