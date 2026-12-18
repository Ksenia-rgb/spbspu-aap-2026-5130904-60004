#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <iosfwd>
#include "shape.hpp"

namespace sierra
{
  void scaleFromPoint(Shape& shape, point_t point, double k);
  rectangle_t joinFrames(rectangle_t a, rectangle_t b);
  void printFrame(std::ostream& out, rectangle_t frame);
}

#endif
