#include "ellipse.hpp"
#include <stdexcept>
#include <cmath>

kayumov::Ellipse::Ellipse(double rx, double ry, const point_t& pos):
  rx_(rx),
  ry_(ry),
  pos_(pos)
{
  if (rx <= 0.0 || ry <= 0.0)
  {
    throw std::invalid_argument("Ellipse radii must be positive");
  }
}

double kayumov::Ellipse::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * rx_ * ry_;
}

kayumov::rectangle_t kayumov::Ellipse::getFrameRect() const
{
  constexpr double DIAMETER_MULT = 2.0;
  return {DIAMETER_MULT * rx_, DIAMETER_MULT * ry_, pos_};
}

void kayumov::Ellipse::move(const point_t& pos)
{
  pos_ = pos;
}

void kayumov::Ellipse::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void kayumov::Ellipse::scale(double factor)
{
  if (factor <= 0.0)
  {
    throw std::invalid_argument("Scale factor must be positive");
  }
  rx_ *= factor;
  ry_ *= factor;
}
kayumov::Shape* kayumov::Ellipse::clone() const
{
  return new Ellipse(*this);
}
