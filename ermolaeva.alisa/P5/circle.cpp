#include "circle.hpp"
#include <cmath>
#include <stdexcept>

ermolaeva::Circle::Circle(const point_t &center, double radius)
    : center_(center), radius_(radius) {
  if (radius <= 0.0) {
    throw std::invalid_argument("radius must be positive");
  }
}

double ermolaeva::Circle::getArea() const {
  return std::acos(-1.0) * radius_ * radius_;
}

ermolaeva::rectangle_t ermolaeva::Circle::getFrameRect() const {
  return {2.0 * radius_, 2.0 * radius_, center_};
}

void ermolaeva::Circle::move(const point_t &p) { center_ = p; }

void ermolaeva::Circle::move(double dx, double dy) {
  center_.x += dx;
  center_.y += dy;
}

void ermolaeva::Circle::scale(double k) {
  if (k <= 0.0) {
    throw std::invalid_argument("scale factor must be positive");
  }
  radius_ *= k;
}
