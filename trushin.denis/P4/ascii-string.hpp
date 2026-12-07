#ifndef ASCII_STRING_HPP
#define ASCII_STRING_HPP
#include <cstddef>
namespace trushin
{
  class AsciiString
  {
  public:
    AsciiString() noexcept;
    explicit AsciiString(const char* str);
    AsciiString(const AsciiString& other);
    AsciiString(AsciiString&& other) noexcept;
    ~AsciiString();
    AsciiString& operator=(const AsciiString& other);
    AsciiString& operator=(AsciiString&& other) noexcept;
    void swap(AsciiString& other) noexcept;

    void insert(size_t pos, char c);
    void erase(size_t pos, size_t count);
    void pushBack(char c);
    void clear() noexcept;
    void reserve(size_t capacity);

    char& operator[](size_t i) noexcept;
    const char& operator[](size_t i) const noexcept;
    char* data() noexcept;
    const char* data() const noexcept;
    const char* cStr() const noexcept;
    size_t size() const noexcept;
    size_t capacity() const noexcept;
    bool empty() const noexcept;

  private:
    size_t size_;
    size_t capacity_;
    char* data_;
  };
}
#endif
