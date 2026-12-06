#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

kayumov::Triangle::Triangle(const point_t &a, const point_t &b,
                            const point_t &c)
    : a_(a), b_(b), c_(c) {
  if (Triangle::getArea() <= 0.0) {
    throw std::invalid_argument("Triangle vertices cannot be collinear");
  }
}

double kayumov::Triangle::getArea() const {
  const double cross =
      (b_.x - a_.x) * (c_.y - a_.y) - (c_.x - a_.x) * (b_.y - a_.y);
  constexpr double HALF = 0.5;
  return HALF * (cross < 0.0 ? -cross : cross);
}

kayumov::rectangle_t kayumov::Triangle::getFrameRect() const {
  const double min_x = std::min({a_.x, b_.x, c_.x});
  const double max_x = std::max({a_.x, b_.x, c_.x});
  const double min_y = std::min({a_.y, b_.y, c_.y});
  const double max_y = std::max({a_.y, b_.y, c_.y});
  constexpr double HALF = 0.5;
  return {max_x - min_x,
          max_y - min_y,
          {(min_x + max_x) * HALF, (min_y + max_y) * HALF}};
}

void kayumov::Triangle::move(const point_t &new_pos) {
  const point_t center = getCenter();
  move(new_pos.x - center.x, new_pos.y - center.y);
}

void kayumov::Triangle::move(double dx, double dy) {
  a_.x += dx;
  a_.y += dy;
  b_.x += dx;
  b_.y += dy;
  c_.x += dx;
  c_.y += dy;
}

void kayumov::Triangle::scale(double factor) {
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  const point_t center = getCenter();
  a_ = {center.x + (a_.x - center.x) * factor,
        center.y + (a_.y - center.y) * factor};
  b_ = {center.x + (b_.x - center.x) * factor,
        center.y + (b_.y - center.y) * factor};
  c_ = {center.x + (c_.x - center.x) * factor,
        center.y + (c_.y - center.y) * factor};
}

kayumov::Shape *kayumov::Triangle::clone() const { return new Triangle(*this); }

kayumov::point_t kayumov::Triangle::getCenter() const {
  constexpr double VERTICES_COUNT = 3.0;
  return {(a_.x + b_.x + c_.x) / VERTICES_COUNT,
          (a_.y + b_.y + c_.y) / VERTICES_COUNT};
}
