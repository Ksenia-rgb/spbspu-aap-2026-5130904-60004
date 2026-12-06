#include "ring.hpp"
#include <cmath>
#include <stdexcept>

sierra::Ring::Ring(point_t center, double outerRadius, double innerRadius):
  center_(center),
  outerRadius_(outerRadius),
  innerRadius_(innerRadius)
{
  if (innerRadius <= 0 || outerRadius <= innerRadius)
  {
    throw std::invalid_argument("Ring: wrong radiuses");
  }
}

double sierra::Ring::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * (outerRadius_ * outerRadius_ - innerRadius_ * innerRadius_);
}

sierra::rectangle_t sierra::Ring::getFrameRect() const
{
  return {outerRadius_ * 2, outerRadius_ * 2, center_};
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
  outerRadius_ *= k;
  innerRadius_ *= k;
}
