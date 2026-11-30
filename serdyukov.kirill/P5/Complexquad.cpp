#include "Complexquad.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace serdyukov {
  namespace complexquadhelp {
    point_t calculatePoint(const point_t& center, double distance, double angle, bool posDir)
    {
      const double direction = posDir ? 1.0 : -1.0;
      point_t point = {center.x + direction * distance * std::cos(angle), center.y * distance * std::sin(angle)};
      return point;
    }
  }

  Complexquad::Complexquad(
      const point_t& center, double distA, double distB, double distC, double distD, double angle1, double angle2):
    center_(center),
    distA_(distA),
    distB_(distB),
    distC_(distC),
    distD_(distD),
    angle1_(angle1),
    angle2_(angle2)
  {
    if (distA_ <= 0.0 || distB_ <= 0.0 || distC_ <= 0.0 || distD_ <= 0.0) {
      throw std::invalid_argument("Invalid parameters for ComplexQuad");
    }
    const double angle_dif = angle2_ - angle1_;
    if (angle_dif <= std::numeric_limits< double >::min()) {
      throw std::invalid_argument("Lines can't be parallel");
    }
  }

  double Complexquad::getArea() const
  {
    const double sin = std::abs(std::sin(angle2_ - angle1_));
    const double area1 = distA_ * distD_ * sin / 2.0;
    const double area2 = distC_ * distB_ * sin / 2.0;
    return area1 + area2;
  }

  rectangle_t Complexquad::getFrameRect() const
  {
    const point_t a = complexquadhelp::calculatePoint(center_, distA_, angle1_, true);
    const point_t b = complexquadhelp::calculatePoint(center_, distB_, angle1_, false);
    const point_t c = complexquadhelp::calculatePoint(center_, distC_, angle2_, true);
    const point_t d = complexquadhelp::calculatePoint(center_, distD_, angle2_, false);

    double minX = std::min(center_.x, a.x);
    minX = std::min(minX, b.x);
    minX = std::min(minX, c.x);
    minX = std::min(minX, d.x);

    double maxX = std::max(center_.x, a.x);
    maxX = std::max(maxX, b.x);
    maxX = std::max(maxX, c.x);
    maxX = std::max(maxX, d.x);

    double minY = std::min(center_.y, a.y);
    minY = std::min(minY, b.y);
    minY = std::min(minY, c.y);
    minY = std::min(minY, d.y);

    double maxY = std::max(center_.y, a.y);
    maxY = std::max(maxY, b.y);
    maxY = std::max(maxY, c.y);
    maxY = std::max(maxY, d.y);

    const point_t frameCenter{(minX + maxX) / 2.0, (minY + maxY) / 2.0};
    return rectangle_t(maxX - minX, maxY - minY, frameCenter);
  }

  void Complexquad::move(const point_t& point)
  {
    center_ = point;
  }
  void Complexquad::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Complexquad::scale(double coefficient)
  {
    if (coefficient <= 0.0) {
      throw std::invalid_argument("Invalid scale coefficient");
    }
    const int mx = std::max({distA_, distB_, distC_, distD_});
    if (std::numeric_limits< double >::max() / coefficient < mx) {
      throw std::invalid_argument("Invalid scale coefficient: overflow");
    }
    distA_ = distA_ * coefficient;
    distB_ = distB_ * coefficient;
    distC_ = distC_ * coefficient;
    distD_ = distD_ * coefficient;
  }
}
