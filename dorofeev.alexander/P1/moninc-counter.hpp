#ifndef MONINC_COUNTER_HPP
#define MONINC_COUNTER_HPP

#include <cstddef>

namespace dorofeev
{
  class MonIncCounter
  {
  private:
    int prev_;
    std::size_t cur_;
    std::size_t best_;
    bool first_;

  public:
    MonIncCounter();

    void operator()(int x);
    std::size_t operator()() const;
  };
}

#endif
