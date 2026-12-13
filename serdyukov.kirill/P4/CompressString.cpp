#include <cstddef>
#include "CompressString.hpp"
#include "String.hpp"

namespace serdyukov
{
  constexpr int total_values = 256;

  void compressString(const String& input, String& output)
  {
    output.clear();
    int frequency[total_values] = {0};
    const char* const data_input = input.data();

    for (std::size_t i = 0; i < input.size(); ++i)
    {
      const unsigned char ch = static_cast< unsigned char >(data_input[i]);
      frequency[ch]++;
    }
    for (std::size_t i = 0; i < input.size(); ++i)
    {
      const unsigned char ch = static_cast< unsigned char >(input[i]);
      if (frequency[ch] > 1)
      {
        frequency[ch] = 1;
        output.pushBack(data_input[i]);
      }
    }
  }
}
