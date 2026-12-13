
#ifndef GREAT_LESS_COUNTER_HPP
#define GREAT_LESS_COUNTER_HPP

#include "ISeqProperty.hpp"

namespace serdyukov
{
  struct GreatLessCounter: public ISeqProperty
  {
  public:
    GreatLessCounter();

  private:
    std::size_t result() const override;
    void next(int value) override;

    int previous_;
    int current_;
    std::size_t result_;
  };
}

#endif
