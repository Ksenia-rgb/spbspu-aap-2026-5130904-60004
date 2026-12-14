#ifndef CLONEABLE_SHAPE_HPP
#define CLONEABLE_SHAPE_HPP

#include <memory>
#include "shape.hpp"

namespace odaci
{
  class CloneableShape: public Shape
  {
  public:
    virtual std::unique_ptr< CloneableShape > clone() const = 0;
  };
}

#endif
