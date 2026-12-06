#include "bubble.hpp"
#include <cmath>
#include <stdexcept>

sierra::Bubble::Bubble(point_t circleCenter, double radius, point_t anchor):
  circleCenter_(circleCenter),
  radius_(radius),
  anchor_(anchor)
{
  if (radius <= 0)
  {
    throw std::invalid_argument("Bubble: radius must be positive");
  }
  const double dx = anchor.x - circleCenter.x;
  const double dy = anchor.y - circleCenter.y;
  const double distance = std::sqrt(dx * dx + dy * dy);
  if (distance == 0.0 || distance >= radius)
  {
    throw std::invalid_argument("Bubble: anchor must be inside, but not in the center");
  }
}

double sierra::Bubble::getArea() const
{
  const double pi = std::acos(-1.0);
  return pi * radius_ * radius_;
}

sierra::rectangle_t sierra::Bubble::getFrameRect() const
{
  return {radius_ * 2, radius_ * 2, circleCenter_};
}

void sierra::Bubble::move(point_t to)
{
  move(to.x - anchor_.x, to.y - anchor_.y);
}

void sierra::Bubble::move(double dx, double dy)
{
  circleCenter_.x += dx;
  circleCenter_.y += dy;
  anchor_.x += dx;
  anchor_.y += dy;
}

void sierra::Bubble::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("Bubble: scale must be positive");
  }
  circleCenter_.x = anchor_.x + (circleCenter_.x - anchor_.x) * k;
  circleCenter_.y = anchor_.y + (circleCenter_.y - anchor_.y) * k;
  radius_ *= k;
}
