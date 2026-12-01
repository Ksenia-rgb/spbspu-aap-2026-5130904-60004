#include "concave.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
double triArea(zabrodotsky::point_t a, zabrodotsky::point_t b,
               zabrodotsky::point_t c) {
  return 0.5 * std::abs((b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y));
}
}

zabrodotsky::Concave::Concave(const point_t &a, const point_t &b,
                              const point_t &c, const point_t &d)
    : a_(a), b_(b), c_(c), d_(d) {
  double s = triArea(a, b, d);
  double s1 = triArea(c, a, b), s2 = triArea(c, b, d), s3 = triArea(c, d, a);
  if (s <= 0 || std::abs(s - (s1 + s2 + s3)) > 1e-9 || s1 == 0 || s2 == 0 ||
      s3 == 0)
    throw std::invalid_argument("Bad concave");
}
double zabrodotsky::Concave::getArea() const {
  return triArea(a_, b_, c_) + triArea(a_, c_, d_);
}
zabrodotsky::rectangle_t zabrodotsky::Concave::getFrameRect() const {
  double minX = std::min({a_.x, b_.x, c_.x, d_.x}),
         maxX = std::max({a_.x, b_.x, c_.x, d_.x});
  double minY = std::min({a_.y, b_.y, c_.y, d_.y}),
         maxY = std::max({a_.y, b_.y, c_.y, d_.y});
  return {maxX - minX, maxY - minY, {(minX + maxX) / 2, (minY + maxY) / 2}};
}
void zabrodotsky::Concave::move(const point_t &pos) {
  move(pos.x - c_.x, pos.y - c_.y);
}
void zabrodotsky::Concave::move(double dx, double dy) {
  a_.x += dx;
  a_.y += dy;
  b_.x += dx;
  b_.y += dy;
  c_.x += dx;
  c_.y += dy;
  d_.x += dx;
  d_.y += dy;
}
void zabrodotsky::Concave::scale(double k) {
  if (k <= 0)
    throw std::invalid_argument("Bad k");
  a_ = {c_.x + (a_.x - c_.x) * k, c_.y + (a_.y - c_.y) * k};
  b_ = {c_.x + (b_.x - c_.x) * k, c_.y + (b_.y - c_.y) * k};
  d_ = {c_.x + (d_.x - c_.x) * k, c_.y + (d_.y - c_.y) * k};
}
