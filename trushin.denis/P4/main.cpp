#include <cstddef>
#include <iostream>
#include <new>
#include "ascii-string.hpp"
#include "read-str.hpp"
#include "variant.hpp"
int main()
{
  size_t count = 0;
  trushin::AsciiString* words = nullptr;
  try
  {
    words = trushin::readWords(std::cin, count, trushin::isSpace);
  }
  catch (const std::bad_alloc&)
  {
    std::cerr << "bad_alloc" << '\n';
    return 1;
  }
  if (count == 0)
  {
    delete[] words;
    if (std::cin.eof())
    {
      std::cerr << "no input" << '\n';
      return 1;
    }
    std::cout << trushin::proverka("") << '\n';
    return 0;
  }
  for (size_t i = 0; i < count; ++i)
  {
    std::cout << trushin::proverka(words[i].cStr()) << '\n';
  }
  delete[] words;
}
