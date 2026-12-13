
#include <iostream>
#include <stdexcept>

#include "SequenceReader.hpp"
#include "ISeqProperty.hpp"
#include "GreatLessCounter.hpp"

int main()
{
  try
  {
    serdyukov::SequenceReader reader;
    serdyukov::GreatLessCounter counter;

    serdyukov::ISeqProperty& property = counter;

    while (true)
    {
      const int value = reader.getNext();

      if (reader.finished())
      {
        break;
      }

      property(value);
    }

    std::cout << property() << '\n';

    return 0;
  }
  catch (const std::invalid_argument& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
