#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace
{
constexpr double HALF = 0.5;
}

zabrodotsky::Triangle::Triangle(const point_t &a, const point_t &b,
                                const point_t &c)
    : a_(a), b_(b), c_(c)
{
  if (getArea() <= 0)
  {
    throw std::invalid_argument("Bad triangle");
  }
}

double zabrodotsky::Triangle::getArea() const
{
  return HALF * std::abs((b_.x - a_.x) * (c_.y - a_.y) -
                         (c_.x - a_.x) * (b_.y - a_.y));
}

zabrodotsky::rectangle_t zabrodotsky::Triangle::getFrameRect() const
{
  const double min_x = std::min({a_.x, b_.x, c_.x});
  const double max_x = std::max({a_.x, b_.x, c_.x});
  const double min_y = std::min({a_.y, b_.y, c_.y});
  const double max_y = std::max({a_.y, b_.y, c_.y});
  return {
      max_x - min_x, max_y - min_y, {(min_x + max_x) / 2, (min_y + max_y) / 2}};
}

void zabrodotsky::Triangle::move(const point_t &pos)
{
  move(pos.x - (a_.x + b_.x + c_.x) / 3, pos.y - (a_.y + b_.y + c_.y) / 3);
}

void zabrodotsky::Triangle::move(double dx, double dy)
{
  a_.x += dx;
  a_.y += dy;
  b_.x += dx;
  b_.y += dy;
  c_.x += dx;
  c_.y += dy;
}

void zabrodotsky::Triangle::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("Bad k");
  }
  const point_t c{(a_.x + b_.x + c_.x) / 3, (a_.y + b_.y + c_.y) / 3};
  a_ = {c.x + (a_.x - c.x) * k, c.y + (a_.y - c.y) * k};
  b_ = {c.x + (b_.x - c.x) * k, c.y + (b_.y - c.y) * k};
  c_ = {c.x + (c_.x - c.x) * k, c.y + (c_.y - c.y) * k};
}
