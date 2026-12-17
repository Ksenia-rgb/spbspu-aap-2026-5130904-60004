#include "shape-utils.hpp"

#include <algorithm>
#include <ostream>
#include <stdexcept>

void alekseev::scaleAtPoint(Shape &shape, const point_t &p, double k) {
  if (k <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  const point_t before = shape.getFrameRect().pos;
  shape.move(p);
  const point_t after = shape.getFrameRect().pos;
  shape.scale(k);
  shape.move((before.x - after.x) * k, (before.y - after.y) * k);
}

alekseev::rectangle_t alekseev::mergeFrames(const rectangle_t &a,
                                            const rectangle_t &b) {
  const double half = 0.5;
  const double left =
      std::min(a.pos.x - a.width * half, b.pos.x - b.width * half);
  const double right =
      std::max(a.pos.x + a.width * half, b.pos.x + b.width * half);
  const double bottom =
      std::min(a.pos.y - a.height * half, b.pos.y - b.height * half);
  const double top =
      std::max(a.pos.y + a.height * half, b.pos.y + b.height * half);
  return {right - left,
          top - bottom,
          {(left + right) * half, (bottom + top) * half}};
}

void alekseev::printFrame(std::ostream &out, const rectangle_t &r) {
  out << "center (" << r.pos.x << ", " << r.pos.y << "), width " << r.width
      << ", height " << r.height;
}

void alekseev::printShapeInfo(std::ostream &out, const Shape &shape,
                              size_t index) {
  out << "  [" << index << "] area = " << shape.getArea() << "; frame: ";
  printFrame(out, shape.getFrameRect());
  out << "\n";
}

double alekseev::crossProduct(const point_t &a, const point_t &b,
                              const point_t &c) {
  return (b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y);
}
