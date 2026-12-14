#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>
#include <iosfwd>
#include "shape.hpp"

namespace odaci
{
  void requirePositive(double value);
  void scaleAround(Shape& shape, const point_t& pivot, double factor);
  void showShapes(std::ostream& out, Shape* const* shapes, std::size_t count);
  int demonstrate(std::istream& in, std::ostream& out, Shape* const* shapes, std::size_t count);
}

#endif
