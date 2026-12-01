#include <iostream>
#include "LocalMaxCounter.hpp"

int main()
{
  std::cout << "Type sequnce of ints, 0 - end of input\n";

  romanov::LocalMaxCounter counter;
  int value = 0;

  while (std::cin >> value && value != 0)
  {
    counter(value);
  }

  if (std::cin.fail())
  {
    std::cerr << "Integers only\n";
    return 1;
  }

  try
  {
    const size_t result = counter();
    std::cout << result << "\n";
  }
  catch (const std::logic_error& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 2;
  }

  return 0;
}
