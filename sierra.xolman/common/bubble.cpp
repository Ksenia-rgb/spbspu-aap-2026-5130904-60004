#include "bubble.hpp"
#include <cmath>
#include <stdexcept>

sierra::Bubble::Bubble(point_t circle_center, double radius, point_t anchor):
  circle_center_(circle_center),
  radius_(radius),
  anchor_(anchor)
{
  if (radius <= 0)
  {
    throw std::invalid_argument("Bubble: radius must be positive");
  }
  const double dx = anchor.x - circle_center.x;
  const double dy = anchor.y - circle_center.y;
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
  return {radius_ * 2, radius_ * 2, circle_center_};
}

void sierra::Bubble::move(point_t to)
{
  move(to.x - anchor_.x, to.y - anchor_.y);
}

void sierra::Bubble::move(double dx, double dy)
{
  circle_center_.x += dx;
  circle_center_.y += dy;
  anchor_.x += dx;
  anchor_.y += dy;
}

void sierra::Bubble::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("Bubble: scale must be positive");
  }
  circle_center_.x = anchor_.x + (circle_center_.x - anchor_.x) * k;
  circle_center_.y = anchor_.y + (circle_center_.y - anchor_.y) * k;
  radius_ *= k;
}

sierra::Shape* sierra::Bubble::clone() const
{
  return new Bubble(*this);
}
