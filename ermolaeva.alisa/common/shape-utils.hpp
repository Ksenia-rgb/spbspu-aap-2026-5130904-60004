#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace ermolaeva {
  rectangle_t unionFrame(const rectangle_t &a, const rectangle_t &b);

  void isoScale(Shape &shape, const point_t &p, double k);
} // namespace ermolaeva

#endif
