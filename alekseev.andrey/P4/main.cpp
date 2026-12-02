#include <cctype>
#include <cstddef>
#include <iostream>
#include <new>
#include <stdexcept>

namespace alekseev
{
  char *removeDigits(char *destination, const char *source);
  char *readLine(std::istream &in);
}

char *alekseev::removeDigits(char *destination, const char *source)
{
  std::size_t dest_index = 0;
  for (std::size_t src_index = 0; source[src_index] != '\0'; ++src_index) {
    const unsigned char ch = static_cast< unsigned char >(source[src_index]);
    if (!std::isdigit(ch)) {
      destination[dest_index] = source[src_index];
      ++dest_index;
    }
  }
  destination[dest_index] = '\0';
  return destination;
}

char *alekseev::readLine(std::istream &in)
{
  const std::size_t initial_capacity = 16;
  const std::size_t growth_factor = 2;
  std::size_t capacity = initial_capacity;
  std::size_t length = 0;
  char *buffer = new char[capacity];

  char ch = '\0';
  if (!in.get(ch)) {
    delete[] buffer;
    throw std::runtime_error("Empty input");
  }

  while (ch != '\n') {
    if (length + 1 >= capacity) {
      const std::size_t new_capacity = capacity * growth_factor;
      char *new_buffer = nullptr;
      try {
        new_buffer = new char[new_capacity];
      } catch (const std::bad_alloc &) {
        delete[] buffer;
        throw;
      }

      for (std::size_t i = 0; i < length; ++i) {
        new_buffer[i] = buffer[i];
      }
      delete[] buffer;
      buffer = new_buffer;
      capacity = new_capacity;
    }
    buffer[length] = ch;
    ++length;
    if (!in.get(ch)) {
      break;
    }
  }

  buffer[length] = '\0';
  return buffer;
}

int main()
{
  char *source = nullptr;
  try {
    source = alekseev::readLine(std::cin);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
  }

  std::size_t length = 0;
  while (source[length] != '\0') {
    ++length;
  }

  char *result = nullptr;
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
