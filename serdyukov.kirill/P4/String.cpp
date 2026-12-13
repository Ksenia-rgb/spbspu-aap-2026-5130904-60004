#include <cstddef>
#include <stdexcept>
#include <utility>
#include <limits>
#include "String.hpp"
#include <iostream>
#include <fstream>

namespace serdyukov
{
  constexpr char basic_char = 'a';
  constexpr std::size_t reservation_const = 2;

  String::String():
    data_(nullptr),
    size_(0),
    capacity_(0)
  {}

  String::String(std::size_t size):
    data_(nullptr),
    size_(size),
    capacity_(size)
  {
    if (size == 0)
    {
      throw std::logic_error("Size can't be non-positive");
    }
    data_ = new char[size];
    for (std::size_t i = 0; i < size; ++i)
    {
      data_[i] = basic_char;
    }
  }

  String::String(String&& other) noexcept:
    data_(other.data_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  String::~String()
  {
    delete[] data_;
  }

  String::String(const String& other):
    data_(nullptr),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    if (capacity_ > 0)
    {
      data_ = new char[capacity_];
      for (std::size_t i = 0; i < size_; ++i)
      {
        data_[i] = other.data_[i];
      }
    }
  }

  String& String::operator=(const String& other)
  {
    if (this != &other)
    {
      String copy(other);
      swap(copy);
    }
    return *this;
  }

  String& String::operator=(String&& other) noexcept
  {
    if (this != &other)
    {
      delete[] data_;
      data_ = other.data_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.capacity_ = 0;
      other.data_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  char& String::operator[](std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("out of range");
    }
    return data_[index];
  }

  const char& String::operator[](std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("out of range");
    }
    return data_[index];
  }

  char* String::data() noexcept
  {
    return data_;
  }

  const char* String::data() const noexcept
  {
    return data_;
  }

  std::size_t String::size() const noexcept
  {
    return size_;
  }

  std::size_t String::capacity() const noexcept
  {
    return capacity_;
  }

  void String::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }

    char* const new_data = new char[new_capacity];
    for (std::size_t i = 0; i < size_; ++i)
    {
      new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
  }

  void String::pushBack(char value)
  {
    if (size() == capacity() && capacity_ > 0)
    {
      if (capacity_ > std::numeric_limits< std::size_t >::max() / reservation_const)
      {
        throw std::length_error("String capacity is too large");
      }
      reserve(size_ * reservation_const);
    }
    if (capacity_ == 0)
    {
      reserve(1);
    }
    data_[size_] = value;
    size_++;
  }
  void String::insert(std::size_t position, char value)
  {
    if (position > size_)
    {
      throw std::out_of_range("out of range");
    }
    if (size_ == capacity_ && capacity_ > 0)
    {
      if (capacity_ > std::numeric_limits< std::size_t >::max() / reservation_const)
      {
        throw std::length_error("String capacity is too large");
      }

      const std::size_t new_capacity = capacity_ * reservation_const;

      reserve(new_capacity);
    }
    if (capacity_ == 0)
    {
      reserve(1);
    }
    for (std::size_t index = size_; index > position; --index)
    {
      data_[index] = data_[index - 1];
    }
    data_[position] = value;

    size_++;
  }

  void String::remove(std::size_t position)
  {
    if (position >= size_)
    {
      throw std::out_of_range("out of range");
    }
    for (std::size_t index = position; index < size_ - 1; ++index)
    {
      data_[index] = data_[index + 1];
    }
    --size_;
  }

  void String::swap(String& copy) noexcept
  {
    std::swap(capacity_, copy.capacity_);
    std::swap(size_, copy.size_);
    std::swap(data_, copy.data_);
  }

  void String::clear() noexcept
  {
    size_ = 0;
  }

  std::ostream& operator<<(std::ostream& output, const String& str)
  {
    for (std::size_t i = 0; i < str.size(); ++i)
    {
      output << str[i];
    }
    return output;
  }

}
