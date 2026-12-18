#include "shape-utils.hpp"
#include <algorithm>
#include <iostream>

void ryabchikov::printFrame(const rectangle_t &frame)
{
  std::cout << "center (" << frame.pos.x << ", " << frame.pos.y << "), ";
  std::cout << "width " << frame.width << ", height " << frame.height << "\n";
}

ryabchikov::rectangle_t ryabchikov::joinFrames(const rectangle_t &first, const rectangle_t &second)
{
  const double left = std::min(first.pos.x - first.width / 2, second.pos.x - second.width / 2);
  const double right = std::max(first.pos.x + first.width / 2, second.pos.x + second.width / 2);
  const double bottom = std::min(first.pos.y - first.height / 2, second.pos.y - second.height / 2);
  const double top = std::max(first.pos.y + first.height / 2, second.pos.y + second.height / 2);
  return rectangle_t{right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
}

void ryabchikov::scaleRelative(Shape &shape, point_t point, double k)
{
  const point_t before = shape.getFrameRect().pos;
  shape.move(point);
  const point_t after = shape.getFrameRect().pos;
  const double dx = (after.x - before.x) * k;
  const double dy = (after.y - before.y) * k;
  shape.scale(k);
  shape.move(-dx, -dy);
}
