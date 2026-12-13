
#ifndef I_SEQ_PROPERTY_HPP
#define I_SEQ_PROPERTY_HPP

#include <cstddef>

namespace serdyukov
{
  struct ISeqProperty
  {
    std::size_t operator()() const
    {
      return result();
    }

    void operator()(int value)
    {
      next(value);
    }

    virtual ~ISeqProperty() = default;

  private:
    virtual std::size_t result() const = 0;
    virtual void next(int value) = 0;
  };
}

#endif
