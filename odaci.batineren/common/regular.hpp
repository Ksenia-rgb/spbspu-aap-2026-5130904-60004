#ifndef REGULAR_HPP
#define REGULAR_HPP

#include <cstddef>
#include "polygon.hpp"

namespace odaci
{
  class Regular: public Polygon
  {
  public:
    std::unique_ptr< CloneableShape > clone() const override;
    Regular(const point_t& center, const point_t& vertex, std::size_t count);
  };
}

#endif
