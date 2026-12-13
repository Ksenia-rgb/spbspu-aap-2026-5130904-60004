#ifndef STRING_HPP
#define STRING_HPP

#include <cstddef>
#include <iostream>
#include <fstream>
namespace serdyukov
{
  class String
  {
  private:
    char* data_;
    std::size_t size_;
    std::size_t capacity_;

  public:
    String();
    String(const String& other);
    String(String&& other) noexcept;
    String(std::size_t size);
    ~String();

    String& operator=(const String& other);
    String& operator=(String&& other) noexcept;

    char& operator[](std::size_t index);
    const char& operator[](std::size_t index) const;

    char* data() noexcept;
    const char* data() const noexcept;

    std::size_t size() const noexcept;
    std::size_t capacity() const noexcept;

    void reserve(std::size_t new_capacity);
    void pushBack(char value);
    void insert(std::size_t position, char value);
    void remove(std::size_t position);
    void clear() noexcept;

    void swap(String& copy) noexcept;

    friend std::ostream& operator<<(std::ostream& output, const String& str);
  };
}
#endif
