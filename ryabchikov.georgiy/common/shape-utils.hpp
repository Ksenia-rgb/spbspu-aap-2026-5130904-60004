#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include "shape.hpp"

namespace ryabchikov
{
  void printFrame(const rectangle_t &frame);
  rectangle_t joinFrames(const rectangle_t &first, const rectangle_t &second);
  void scaleRelative(Shape &shape, point_t point, double k);
}

#endif
