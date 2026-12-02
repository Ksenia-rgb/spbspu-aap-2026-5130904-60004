#include <iostream>
#include <cctype>
#include <new>

namespace alekseev
{
  char * removeDigits(char * destination, const char * source);
  char * readLine(std::istream & in);
}

char * alekseev::removeDigits(char * destination, const char * source)
{
  size_t destIndex = 0;
  for (size_t srcIndex = 0; source[srcIndex] != '\0'; ++srcIndex) {
    unsigned char ch = static_cast< unsigned char >(source[srcIndex]);
    if (!std::isdigit(ch)) {
      destination[destIndex] = source[srcIndex];
      ++destIndex;
    }
  }
  destination[destIndex] = '\0';
  return destination;
}

char * alekseev::readLine(std::istream & in)
{
  size_t capacity = 16;
  size_t length = 0;
  char * buffer = new char[capacity];

  char ch = '\0';
  while (in.get(ch) && ch != '\n') {
    if (length + 1 >= capacity) {
      size_t newCapacity = capacity * 2;
      char * newBuffer = nullptr;
      try {
        newBuffer = new char[newCapacity];
      } catch (const std::bad_alloc &) {
        delete[] buffer;
        throw;
      }

      for (size_t i = 0; i < length; ++i) {
        newBuffer[i] = buffer[i];
      }
      delete[] buffer;
      buffer = newBuffer;
      capacity = newCapacity;
    }
    buffer[length] = ch;
    ++length;
  }

  buffer[length] = '\0';
  return buffer;
}

int main()
{
  char * source = nullptr;
  try {
    source = alekseev::readLine(std::cin);
  } catch (const std::bad_alloc &) {
    std::cerr << "Error: Failed to allocate memory for input string\n";
    return 1;
  }

  size_t length = 0;
  while (source[length] != '\0') {
    ++length;
  }

  char * result = nullptr;
  try {
    result = new char[length + 1];
  } catch (const std::bad_alloc &) {
    delete[] source;
    std::cerr << "Error: Failed to allocate memory for result string\n";
    return 1;
  }

  alekseev::removeDigits(result, source);
  std::cout << result << '\n';

  delete[] result;
  delete[] source;
  return 0;
}
