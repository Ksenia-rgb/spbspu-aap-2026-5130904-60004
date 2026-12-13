#include <iostream>
#include <cstddef>
#include <new>
#include <utility>
#include <exception>

#include "String.hpp"
#include "StringInput.hpp"
#include "CompressString.hpp"

int main()
{
  serdyukov::String* words = nullptr;
  serdyukov::String* results = nullptr;
  std::size_t word_count = 0;
  bool finished = false;
  try
  {
    serdyukov::String word;
    while (!finished)
    {
      serdyukov::getline(std::cin, word, serdyukov::isSpace, finished);
      if (word.size() > 0)
      {
        serdyukov::String* const new_words = new serdyukov::String[word_count + 1];

        for (std::size_t i = 0; i < word_count; ++i)
        {
          new_words[i] = words[i];
        }
        new_words[word_count] = word;

        delete[] words;
        words = new_words;

        ++word_count;
      }
    }
    results = new serdyukov::String[word_count];
    for (std::size_t i = 0; i < word_count; ++i)
    {
      serdyukov::compressString(words[i], results[i]);
    }
    for (std::size_t i = 0; i < word_count; ++i)
    {
      if (results[i].size() == 0)
      {
        std::cout << "No repeated chars\n";
      }
      else
      {
        std::cout << results[i] << '\n';
      }
    }

    delete[] results;
    delete[] words;
    return 0;
  }
  catch (const std::bad_alloc&)
  {
    delete[] results;
    delete[] words;
    std::cerr << "Bad memory allocation\n";
    return 1;
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    delete[] words;
    delete[] results;
    return 1;
  }
}
