#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace maldonado {
  Triangle::Triangle(const point_t &a, const point_t &b, const point_t &c):
    a_(a),
    b_(b),
    c_(c)
  {
    if (getArea() == 0.0) {
      throw std::invalid_argument("invalid triangle");
    }
  }

  point_t Triangle::getCenter() const
  {
    return {(a_.x + b_.x + c_.x) / 3.0, (a_.y + b_.y + c_.y) / 3.0};
  }

  double Triangle::getArea() const
  {
    const double area = a_.x * (b_.y - c_.y) + b_.x * (c_.y - a_.y) + c_.x * (a_.y - b_.y);
    return std::abs(area) / 2.0;
  }

  rectangle_t Triangle::getFrameRect() const
  {
    const double minX = std::min({a_.x, b_.x, c_.x});
    const double maxX = std::max({a_.x, b_.x, c_.x});
    const double minY = std::min({a_.y, b_.y, c_.y});
    const double maxY = std::max({a_.y, b_.y, c_.y});
    const double width = maxX - minX;
    const double height = maxY - minY;
    return {width, height, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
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
    if (k <= 0.0) {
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
