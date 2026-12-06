#include "ascii-string.hpp"
#include <stdexcept>
#include <utility>
namespace trushin
{
  AsciiString::AsciiString() noexcept:
    size_(0),
    capacity_(0),
    data_(nullptr)
  {}

  AsciiString::AsciiString(const char* str):
    AsciiString()
  {
    size_t len = 0;
    while (str[len] != '\0')
    {
      ++len;
    }
    reserve(len);
    for (size_t i = 0; i < len; ++i)
    {
      data_[i] = str[i];
    }
    size_ = len;
    data_[size_] = '\0';
  }

  AsciiString::AsciiString(const AsciiString& other):
    size_(other.size_),
    capacity_(other.size_),
    data_(other.size_ == 0 ? nullptr : new char[other.size_ + 1])
  {
    for (size_t i = 0; i < size_; ++i)
    {
      data_[i] = other.data_[i];
    }
    if (data_ != nullptr)
    {
      data_[size_] = '\0';
    }
  }

  AsciiString::AsciiString(AsciiString&& other) noexcept:
    size_(other.size_),
    capacity_(other.capacity_),
    data_(other.data_)
  {
    other.size_ = 0;
    other.capacity_ = 0;
    other.data_ = nullptr;
  }

  AsciiString::~AsciiString()
  {
    delete[] data_;
  }

  AsciiString& AsciiString::operator=(const AsciiString& other)
  {
    if (this != &other)
    {
      AsciiString copy(other);
      swap(copy);
    }
    return *this;
  }

  AsciiString& AsciiString::operator=(AsciiString&& other) noexcept
  {
    if (this != &other)
    {
      AsciiString tmp(std::move(other));
      swap(tmp);
    }
    return *this;
  }

  void AsciiString::swap(AsciiString& other) noexcept
  {
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
    std::swap(data_, other.data_);
  }

  void AsciiString::reserve(size_t capacity)
  {
    if (capacity <= capacity_ && data_ != nullptr)
    {
      return;
    }
    char* const fresh = new char[capacity + 1];
    for (size_t i = 0; i < size_; ++i)
    {
      fresh[i] = data_[i];
    }
    fresh[size_] = '\0';
    delete[] data_;
    data_ = fresh;
    capacity_ = capacity;
  }

  void AsciiString::insert(size_t pos, char c)
  {
    if (pos > size_)
    {
      throw std::out_of_range("bad position");
    }
    if (size_ == capacity_ || data_ == nullptr)
    {
      const size_t minCapacity = 8;
      reserve(capacity_ < minCapacity ? minCapacity : capacity_ + capacity_ / 2);
    }
    for (size_t i = size_; i > pos; --i)
    {
      data_[i] = data_[i - 1];
    }
    data_[pos] = c;
    ++size_;
    data_[size_] = '\0';
  }

  void AsciiString::erase(size_t pos, size_t count)
  {
    if (pos > size_)
    {
      throw std::out_of_range("bad position");
    }
    if (count > size_ - pos)
    {
      count = size_ - pos;
    }
    for (size_t i = pos + count; i <= size_; ++i)
    {
      data_[i - count] = data_[i];
    }
    size_ -= count;
  }

  void AsciiString::pushBack(char c)
  {
    insert(size_, c);
  }

  void AsciiString::clear() noexcept
  {
    size_ = 0;
    if (data_ != nullptr)
    {
      data_[0] = '\0';
    }
  }

  char& AsciiString::operator[](size_t i) noexcept
  {
    return data_[i];
  }

  const char& AsciiString::operator[](size_t i) const noexcept
  {
    return data_[i];
  }

  char* AsciiString::data() noexcept
  {
    return data_;
  }

  const char* AsciiString::data() const noexcept
  {
    return data_;
  }

  const char* AsciiString::cStr() const noexcept
  {
    return data_ == nullptr ? "" : data_;
  }

  size_t AsciiString::size() const noexcept
  {
    return size_;
  }

  size_t AsciiString::capacity() const noexcept
  {
    return capacity_;
  }

  bool AsciiString::empty() const noexcept
  {
    return size_ == 0;
  }
}
