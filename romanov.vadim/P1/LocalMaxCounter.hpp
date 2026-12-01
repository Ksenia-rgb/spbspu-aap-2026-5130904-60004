#ifndef LOCAL_MAX_COUNTER_HPP
#define LOCAL_MAX_COUNTER_HPP

#include <cstddef>
namespace romanov
{
  class LocalMaxCounter
  {
  public:
    LocalMaxCounter();
    void operator()(int next);
    size_t operator()() const;
  private:
    int first_;
    int second_;
    int third_;
    size_t count_;
    size_t local_max_count_;
  };
}

#endif
