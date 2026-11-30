#include "base-types.hpp"
#include "Concave.hpp"
#include <stdexcept>
#include <limits>
#include <cmath>
#include <algorithm>

namespace serdyukov {

  namespace concavehelper {

    point_t calculatePoint(const point_t& center, double radius, double angle)
    {
      point_t point = {center.x + radius * std::cos(angle), center.y + radius * std::sin(angle)};
      return point;
    }
  }
  Concave::Concave(const point_t& center, double r1, double r2, double r3, double angle1, double angle2, double angle3):
    center_(center),
    r1_(r1),
    r2_(r2),
    r3_(r3),
    angle1_(angle1),
    angle2_(angle2),
    angle3_(angle3)
  {
    if (r1_ <= 0.0 || r2_ <= 0.0 || r3_ <= 0.0) {
      throw std::invalid_argument("Invalid parameters for concave");
    }
    const double PI = std::acos(-1.0);
    const double gap12 = angle2_ - angle1_;
    const double gap23 = angle3_ - angle2_;
    const double gap31 = (2 * PI) - (angle3_ - angle1_);
    if (!(gap12 > 0.0 && gap12 < PI && gap23 > 0.0 && gap23 < PI && gap31 > 0.0 && gap31 < PI)) {
      throw std::invalid_argument("Angles incorrect for concave");
    }
  }

  double Concave::getArea() const
  {
    const double area1 = r1_ * r2_ * std::sin(angle2_ - angle1_) / 2.0;
    const double area2 = r2_ * r3_ * std::sin(angle3_ - angle2_) / 2.0;
    return area1 + area2;
  }

  rectangle_t Concave::getFrameRect() const
  {
    const point_t a = concavehelper::calculatePoint(center_, r1_, angle1_);
    const point_t b = concavehelper::calculatePoint(center_, r2_, angle2_);
    const point_t c = concavehelper::calculatePoint(center_, r3_, angle3_);

    double minX = std::min(center_.x, a.x);
    minX = std::min(minX, b.x);
    minX = std::min(minX, c.x);

    double maxX = std::max(center_.x, a.x);
    maxX = std::max(maxX, b.x);
    maxX = std::max(maxX, c.x);

    double minY = std::min(center_.y, a.y);
    minY = std::min(minY, b.y);
    minY = std::min(minY, c.y);

    double maxY = std::max(center_.y, a.y);
    maxY = std::max(maxY, b.y);
    maxY = std::max(maxY, c.y);

    const point_t frameCenter{(minX + maxX) / 2.0, (minY + maxY) / 2.0};
    return rectangle_t(maxX - minX, maxY - minY, frameCenter);
  }
  void Concave::move(const point_t& point)
  {
    center_ = point;
  }

  void Concave::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Concave::scale(double coefficient)
  {
    if (coefficient <= 0.0) {
      throw std::invalid_argument("Invalid scale coefficient");
    }
    if (std::numeric_limits< double >::max() / coefficient < std::max({r1_, r2_, r3_})) {
      throw std::invalid_argument("Double overflow while scaling");
    }
    r1_ *= coefficient;
    r2_ *= coefficient;
    r3_ *= coefficient;
  }
}
