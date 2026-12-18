#include "ring.hpp"
#include <cmath>
#include <stdexcept>

sierra::Ring::Ring(point_t center, double outer_radius, double inner_radius):
  center_(center),
  outer_radius_(outer_radius),
  inner_radius_(inner_radius)
{
  if (inner_radius <= 0 || outer_radius <= inner_radius)
  {
    throw std::invalid_argument("Ring: wrong radiuses");
  }
}

double sierra::Ring::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * (outer_radius_ * outer_radius_ - inner_radius_ * inner_radius_);
}

sierra::rectangle_t sierra::Ring::getFrameRect() const
{
  return {outer_radius_ * 2, outer_radius_ * 2, center_};
}

void sierra::Ring::move(point_t to)
{
  center_ = to;
}

void sierra::Ring::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void sierra::Ring::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("Ring: scale must be positive");
  }
  outer_radius_ *= k;
  inner_radius_ *= k;
}

sierra::Shape* sierra::Ring::clone() const
{
  return new Ring(*this);
}
