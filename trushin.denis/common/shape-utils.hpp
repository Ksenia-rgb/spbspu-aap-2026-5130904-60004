#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP
#include <cstddef>
#include <iosfwd>
#include "shape.hpp"
namespace trushin
{
  void scaleFigure(Shape& s, double k, point_t p);
  rectangle_t generalRect(const Shape* const* s, size_t n);
  void printFrame(std::ostream& out, const rectangle_t& r);
}
#endif
