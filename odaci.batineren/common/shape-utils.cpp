#include "shape-utils.hpp"
#include <algorithm>
#include <cmath>
#include <iomanip>
#include <istream>
#include <ostream>
#include <stdexcept>

namespace
{
  void printFrame(std::ostream& out, const odaci::rectangle_t& frame)
  {
    out << frame.pos.x - frame.width / 2 << ' ' << frame.pos.y - frame.height / 2 << ' '
        << frame.pos.x + frame.width / 2 << ' ' << frame.pos.y + frame.height / 2;
  }
}

void odaci::requirePositive(double value)
{
  if (!(value > 0.0) || !std::isfinite(value))
  {
    throw std::invalid_argument("Expected a finite positive value");
  }
}

void odaci::scaleAround(Shape& shape, const point_t& pivot, double factor)
{
  requirePositive(factor);
  const point_t frameBefore = shape.getFrameRect().pos;
  shape.scale(factor);
  const point_t frameAfter = shape.getFrameRect().pos;
  shape.move(pivot.x + factor * (frameBefore.x - pivot.x) - frameAfter.x,
      pivot.y + factor * (frameBefore.y - pivot.y) - frameAfter.y);
}

void odaci::showShapes(std::ostream& out, Shape* const* shapes, std::size_t count)
{
  double total = 0.0;
  for (std::size_t i = 0; i < count; ++i)
  {
    total += shapes[i]->getArea();
  }
  out << total;
  if (count != 0)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double left = first.pos.x - first.width / 2;
    double right = first.pos.x + first.width / 2;
    double bottom = first.pos.y - first.height / 2;
    double top = first.pos.y + first.height / 2;
    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      out << ' ' << shapes[i]->getArea() << ' ';
      printFrame(out, frame);
      left = std::min(left, frame.pos.x - frame.width / 2);
      right = std::max(right, frame.pos.x + frame.width / 2);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2);
      top = std::max(top, frame.pos.y + frame.height / 2);
    }
    out << ' ' << left << ' ' << bottom << ' ' << right << ' ' << top;
  }
  out << '\n';
}

int odaci::demonstrate(std::istream& in, std::ostream& out, Shape* const* shapes, std::size_t count)
{
  out << std::fixed << std::setprecision(1);
  showShapes(out, shapes, count);
  point_t pivot = {};
  double factor = 0.0;
  if (!(in >> pivot.x >> pivot.y >> factor) || !std::isfinite(pivot.x) || !std::isfinite(pivot.y))
  {
    throw std::invalid_argument("Expected x y scale");
  }
  requirePositive(factor);
  for (std::size_t i = 0; i < count; ++i)
  {
    scaleAround(*shapes[i], pivot, factor);
  }
  showShapes(out, shapes, count);
  return 0;
}
