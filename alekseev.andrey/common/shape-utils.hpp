#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <iosfwd>
#include "base-types.hpp"
#include "shape.hpp"

namespace alekseev
{
  void scaleAtPoint(Shape & shape, const point_t & p, double k);
  rectangle_t mergeFrames(const rectangle_t & a, const rectangle_t & b);
  double crossProduct(const point_t & a, const point_t & b, const point_t & c);
  void printFrame(std::ostream & out, const rectangle_t & r);
  void printShapeInfo(std::ostream & out, const Shape & shape, size_t index);
}

#endif
