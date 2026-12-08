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
    const double k_zero = 0.0;
    const double k_half = 0.5;
    const double k_third = 1.0 / 3.0;
  }

  Triangle::Triangle(const point_t &a, const point_t &b, const point_t &c):
    a_(a),
    b_(b),
    c_(c)
  {
    if (getArea() == k_zero)
    {
      throw std::invalid_argument("invalid triangle");
    }
  }

  point_t Triangle::getCenter() const
  {
    return {(a_.x + b_.x + c_.x) * k_third, (a_.y + b_.y + c_.y) * k_third};
  }

  double Triangle::getArea() const
  {
    const double area = a_.x * (b_.y - c_.y) + b_.x * (c_.y - a_.y) + c_.x * (a_.y - b_.y);
    return std::abs(area) * k_half;
  }

  rectangle_t Triangle::getFrameRect() const
  {
    const double min_x = std::min({a_.x, b_.x, c_.x});
    const double max_x = std::max({a_.x, b_.x, c_.x});
    const double min_y = std::min({a_.y, b_.y, c_.y});
    const double max_y = std::max({a_.y, b_.y, c_.y});
    const double width = max_x - min_x;
    const double height = max_y - min_y;
    return {width, height, {(min_x + max_x) * k_half, (min_y + max_y) * k_half}};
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
    if (k <= k_zero)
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
