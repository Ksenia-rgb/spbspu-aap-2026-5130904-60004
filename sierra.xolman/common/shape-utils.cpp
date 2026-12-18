#include "shape-utils.hpp"
#include <algorithm>
#include <ostream>

void sierra::scaleFromPoint(Shape& shape, point_t point, double k)
{
  const point_t before = shape.getFrameRect().pos;
  shape.move(point);
  const point_t after = shape.getFrameRect().pos;
  const double dx = before.x - after.x;
  const double dy = before.y - after.y;
  shape.scale(k);
  shape.move(dx * k, dy * k);
}

sierra::rectangle_t sierra::joinFrames(rectangle_t a, rectangle_t b)
{
  const double left = std::min(a.pos.x - a.width / 2, b.pos.x - b.width / 2);
  const double right = std::max(a.pos.x + a.width / 2, b.pos.x + b.width / 2);
  const double bottom = std::min(a.pos.y - a.height / 2, b.pos.y - b.height / 2);
  const double top = std::max(a.pos.y + a.height / 2, b.pos.y + b.height / 2);
  return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
}

void sierra::printFrame(std::ostream& out, rectangle_t frame)
{
  out << "width " << frame.width << ", height " << frame.height;
  out << ", center (" << frame.pos.x << ", " << frame.pos.y << ")";
}
