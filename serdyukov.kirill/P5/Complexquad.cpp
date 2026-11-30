#include "Complexquad.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace serdyukov {
  constexpr double half = 0.5;
  namespace complexquadhelp {
    point_t calculatePoint(const point_t& center, double distance, double angle, bool pos_dir)
    {
      const double direction = pos_dir ? 1.0 : -1.0;
      point_t point = {center.x + direction * distance * std::cos(angle), center.y * distance * std::sin(angle)};
      return point;
    }
  }

  Complexquad::Complexquad(
      const point_t& center, double dist_a, double dist_b, double dist_c, double dist_d, double angle1, double angle2):
    center_(center),
    distA_(dist_a),
    distB_(dist_b),
    distC_(dist_c),
    distD_(dist_d),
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
    const double area1 = distA_ * distD_ * sin * half;
    const double area2 = distC_ * distB_ * sin * half;
    return area1 + area2;
  }

  rectangle_t Complexquad::getFrameRect() const
  {
    const point_t a = complexquadhelp::calculatePoint(center_, distA_, angle1_, true);
    const point_t b = complexquadhelp::calculatePoint(center_, distB_, angle1_, false);
    const point_t c = complexquadhelp::calculatePoint(center_, distC_, angle2_, true);
    const point_t d = complexquadhelp::calculatePoint(center_, distD_, angle2_, false);

    double min_x = std::min(center_.x, a.x);
    min_x = std::min(min_x, b.x);
    min_x = std::min(min_x, c.x);
    min_x = std::min(min_x, d.x);

    double max_x = std::max(center_.x, a.x);
    max_x = std::max(max_x, b.x);
    max_x = std::max(max_x, c.x);
    max_x = std::max(max_x, d.x);

    double min_y = std::min(center_.y, a.y);
    min_y = std::min(min_y, b.y);
    min_y = std::min(min_y, c.y);
    min_y = std::min(min_y, d.y);

    double max_y = std::max(center_.y, a.y);
    max_y = std::max(max_y, b.y);
    max_y = std::max(max_y, c.y);
    max_y = std::max(max_y, d.y);

    const point_t frameCenter{(min_x + max_x) * half, (min_y + max_y) * half};
    return rectangle_t(max_x - min_x, max_y - min_y, frameCenter);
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
