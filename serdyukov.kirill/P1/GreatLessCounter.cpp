
#include "GreatLessCounter.hpp"

namespace serdyukov
{
  GreatLessCounter::GreatLessCounter():
    previous_(0),
    current_(0),
    result_(0)
  {}

  std::size_t GreatLessCounter::result() const
  {
    return result_;
  }

  void GreatLessCounter::next(int value)
  {
    if (previous_ != 0 && current_ < previous_ && current_ > value)
    {
      ++result_;
    }

    previous_ = current_;
    current_ = value;
  }
}
