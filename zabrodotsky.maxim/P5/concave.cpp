#include "concave.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
constexpr double HALF = 0.5;
constexpr double EPSILON = 1e-9;

double triArea(zabrodotsky::point_t a, zabrodotsky::point_t b,
               zabrodotsky::point_t c) {
  return HALF * std::abs((b.x - a.x) * (c.y - a.y) - (c.x - a.x) * (b.y - a.y));
}
} // namespace

zabrodotsky::Concave::Concave(const point_t &a, const point_t &b,
                              const point_t &c, const point_t &d)
    : a_(a), b_(b), c_(c), d_(d) {
  const double s = triArea(a, b, d);
  const double s1 = triArea(c, a, b);
  const double s2 = triArea(c, b, d);
  const double s3 = triArea(c, d, a);
  if (s <= 0 || std::abs(s - (s1 + s2 + s3)) > EPSILON || s1 == 0 || s2 == 0 ||
      s3 == 0) {
    throw std::invalid_argument("Bad concave");
  }
}

double zabrodotsky::Concave::getArea() const {
  return triArea(a_, b_, c_) + triArea(a_, c_, d_);
}

zabrodotsky::rectangle_t zabrodotsky::Concave::getFrameRect() const {
  const double min_x = std::min({a_.x, b_.x, c_.x, d_.x});
  const double max_x = std::max({a_.x, b_.x, c_.x, d_.x});
  const double min_y = std::min({a_.y, b_.y, c_.y, d_.y});
  const double max_y = std::max({a_.y, b_.y, c_.y, d_.y});
  return {
      max_x - min_x, max_y - min_y, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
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
  if (k <= 0) {
    throw std::invalid_argument("Bad k");
  }
  a_ = {c_.x + (a_.x - c_.x) * k, c_.y + (a_.y - c_.y) * k};
  b_ = {c_.x + (b_.x - c_.x) * k, c_.y + (b_.y - c_.y) * k};
  d_ = {c_.x + (d_.x - c_.x) * k, c_.y + (d_.y - c_.y) * k};
}
