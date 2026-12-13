#include "SequenceReader.hpp"
#include <stdexcept>
#include <iostream>

namespace serdyukov
{
  SequenceReader::SequenceReader():
    finished_(false)
  {}
  int SequenceReader::getNext()
  {
    double val = 0.0;

    if (!(std::cin >> val))
    {
      throw std::invalid_argument("Incorrect input");
    }

    if (val != static_cast< int >(val))
    {
      throw std::invalid_argument("Incorrect input");
    }

    const int result = static_cast< int >(val);

    if (result == 0)
    {
      finished_ = true;
    }
    return result;
  }
  bool SequenceReader::finished() const
  {
    return finished_;
  }
}
