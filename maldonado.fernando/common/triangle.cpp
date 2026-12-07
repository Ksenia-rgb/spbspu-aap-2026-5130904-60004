#include "triangle.hpp"
#include "base-types.hpp"
#include "shape.hpp"
#include <algorithm>
#include <cmath>
#include <initializer_list>
#include <stdexcept>

namespace maldonado
{
  namespace
  {
    constexpr double kZero = 0.0;
    constexpr double kHalf = 0.5;
    constexpr double kThird = 1.0 / 3.0;
  }

  Triangle::Triangle(const point_t &a, const point_t &b, const point_t &c):
    a_(a),
    b_(b),
    c_(c)
  {
    if (getArea() == kZero)
    {
      throw std::invalid_argument("invalid triangle");
    }
  }

  point_t Triangle::getCenter() const
  {
    return {(a_.x + b_.x + c_.x) * kThird, (a_.y + b_.y + c_.y) * kThird};
  }

  double Triangle::getArea() const
  {
    const double area = a_.x * (b_.y - c_.y) + b_.x * (c_.y - a_.y) + c_.x * (a_.y - b_.y);
    return std::abs(area) * kHalf;
  }

  rectangle_t Triangle::getFrameRect() const
  {
    const double minX = std::min({a_.x, b_.x, c_.x});
    const double maxX = std::max({a_.x, b_.x, c_.x});
    const double minY = std::min({a_.y, b_.y, c_.y});
    const double maxY = std::max({a_.y, b_.y, c_.y});
    const double width = maxX - minX;
    const double height = maxY - minY;
    return {width, height, {(minX + maxX) * kHalf, (minY + maxY) * kHalf}};
  }

  void Triangle::move(const point_t &p)
  {
    const point_t center = getCenter();
    move(p.x - center.x, p.y - center.y);
  }

  void Triangle::move(double dx, double dy)
  {
    a_.x += dx;
    a_.y += dy;
    b_.x += dx;
    b_.y += dy;
    c_.x += dx;
    c_.y += dy;
  }

  void Triangle::scale(double k)
  {
    if (k <= kZero)
    {
      throw std::invalid_argument("invalid scale");
    }
    const point_t center = getCenter();
    a_.x = center.x + (a_.x - center.x) * k;
    a_.y = center.y + (a_.y - center.y) * k;
    b_.x = center.x + (b_.x - center.x) * k;
    b_.y = center.y + (b_.y - center.y) * k;
    c_.x = center.x + (c_.x - center.x) * k;
    c_.y = center.y + (c_.y - center.y) * k;
  }

  Shape *Triangle::clone() const
  {
    return new Triangle(*this);
  }
}
