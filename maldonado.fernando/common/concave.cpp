#include "concave.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace maldonado {
  namespace {
    double cross(const point_t &o, const point_t &a, const point_t &b)
    {
      return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
    }

    double areaTri(const point_t &a, const point_t &b, const point_t &c)
    {
      return std::abs(cross(a, b, c)) / 2.0;
    }

    bool onSegment(const point_t &a, const point_t &b, const point_t &c)
    {
      return std::min(a.x, b.x) <= c.x && c.x <= std::max(a.x, b.x) && std::min(a.y, b.y) <= c.y
        && c.y <= std::max(a.y, b.y) && cross(a, b, c) == 0.0;
    }

    bool segmentsIntersect(const point_t &a, const point_t &b, const point_t &c, const point_t &d)
    {
      const double o1 = cross(a, b, c);
      const double o2 = cross(a, b, d);
      const double o3 = cross(c, d, a);
      const double o4 = cross(c, d, b);

      if (((o1 > 0.0 && o2 < 0.0) || (o1 < 0.0 && o2 > 0.0))
        && ((o3 > 0.0 && o4 < 0.0) || (o3 < 0.0 && o4 > 0.0))) {
        return true;
      }
      if (o1 == 0.0 && onSegment(a, b, c)) {
        return true;
      }
      if (o2 == 0.0 && onSegment(a, b, d)) {
        return true;
      }
      if (o3 == 0.0 && onSegment(c, d, a)) {
        return true;
      }
      if (o4 == 0.0 && onSegment(c, d, b)) {
        return true;
      }
      return false;
    }

    bool isPointInsideTri(const point_t &p, const point_t &a, const point_t &b, const point_t &c)
    {
      const double s = areaTri(a, b, c);
      const double s1 = areaTri(p, b, c);
      const double s2 = areaTri(a, p, c);
      const double s3 = areaTri(a, b, p);
      return std::abs((s1 + s2 + s3) - s) < 1e-9 && s1 > 1e-9 && s2 > 1e-9 && s3 > 1e-9;
    }

    bool isConcaveQuad(const point_t &a, const point_t &b, const point_t &c, const point_t &d)
    {
      if (segmentsIntersect(a, b, c, d) || segmentsIntersect(b, c, d, a)) {
        return false;
      }
      return isPointInsideTri(d, a, b, c) || isPointInsideTri(c, a, b, d) || isPointInsideTri(b, a, c, d)
        || isPointInsideTri(a, b, c, d);
    }
  }

  Concave::Concave(const point_t &a, const point_t &b, const point_t &c, const point_t &d):
    a_(a),
    b_(b),
    c_(c),
    d_(d)
  {
    if (!isConcaveQuad(a_, b_, c_, d_)) {
      throw std::invalid_argument("invalid concave");
    }
  }

  point_t Concave::getCenter() const
  {
    if (isPointInsideTri(d_, a_, b_, c_)) {
      return d_;
    }
    if (isPointInsideTri(c_, a_, b_, d_)) {
      return c_;
    }
    if (isPointInsideTri(b_, a_, c_, d_)) {
      return b_;
    }
    return a_;
  }

  double Concave::getArea() const
  {
    const double area = (a_.x * b_.y - b_.x * a_.y) + (b_.x * c_.y - c_.x * b_.y) + (c_.x * d_.y - d_.x * c_.y)
      + (d_.x * a_.y - a_.x * d_.y);
    return std::abs(area) / 2.0;
  }

  rectangle_t Concave::getFrameRect() const
  {
    const double minX = std::min({a_.x, b_.x, c_.x, d_.x});
    const double maxX = std::max({a_.x, b_.x, c_.x, d_.x});
    const double minY = std::min({a_.y, b_.y, c_.y, d_.y});
    const double maxY = std::max({a_.y, b_.y, c_.y, d_.y});
    const double width = maxX - minX;
    const double height = maxY - minY;
    return {width, height, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void Concave::move(const point_t &p)
  {
    const point_t center = getCenter();
    move(p.x - center.x, p.y - center.y);
  }

  void Concave::move(double dx, double dy)
  {
    a_.x += dx;
    a_.y += dy;
    b_.x += dx;
    b_.y += dy;
    c_.x += dx;
    c_.y += dy;
    d_.x += dx;
    d_.y += dy;
  }

  void Concave::scale(double k)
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
    d_.x = center.x + (d_.x - center.x) * k;
    d_.y = center.y + (d_.y - center.y) * k;
  }


  Shape *Concave::clone() const
  {
    return new Concave(*this);
  }
}
