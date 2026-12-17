#include "complexquad.hpp"

#include "shape-utils.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace {
bool areCrossing(const alekseev::point_t &a, const alekseev::point_t &b,
                 const alekseev::point_t &c, const alekseev::point_t &d) {
  const double o1 = alekseev::crossProduct(a, b, c);
  const double o2 = alekseev::crossProduct(a, b, d);
  const double o3 = alekseev::crossProduct(c, d, a);
  const double o4 = alekseev::crossProduct(c, d, b);
  return (o1 * o2 < 0.0) && (o3 * o4 < 0.0);
}

double getTriangleArea(const alekseev::point_t &a, const alekseev::point_t &b,
                       const alekseev::point_t &c) {
  const double half = 0.5;
  return std::abs(alekseev::crossProduct(a, b, c)) * half;
}
} // namespace

alekseev::Complexquad::Complexquad(const point_t &a, const point_t &b,
                                   const point_t &c, const point_t &d)
    : v_{a, b, c, d} {
  if (areCrossing(a, b, c, d)) {
    return;
  }
  if (areCrossing(b, c, d, a)) {
    v_[0] = b;
    v_[1] = c;
    v_[2] = d;
    v_[3] = a;
    return;
  }
  throw std::invalid_argument("No pair of sides intersects");
}

alekseev::point_t alekseev::Complexquad::center() const {
  const point_t &a = v_[0];
  const point_t &b = v_[1];
  const point_t &c = v_[2];
  const point_t &d = v_[3];
  const double denom = (b.x - a.x) * (d.y - c.y) - (b.y - a.y) * (d.x - c.x);
  const double t =
      ((c.x - a.x) * (d.y - c.y) - (c.y - a.y) * (d.x - c.x)) / denom;
  return {a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t};
}

double alekseev::Complexquad::getArea() const {
  const point_t p = center();
  return getTriangleArea(p, v_[1], v_[2]) + getTriangleArea(p, v_[3], v_[0]);
}

alekseev::rectangle_t alekseev::Complexquad::getFrameRect() const {
  const double half = 0.5;
  const double left = std::min({v_[0].x, v_[1].x, v_[2].x, v_[3].x});
  const double right = std::max({v_[0].x, v_[1].x, v_[2].x, v_[3].x});
  const double bottom = std::min({v_[0].y, v_[1].y, v_[2].y, v_[3].y});
  const double top = std::max({v_[0].y, v_[1].y, v_[2].y, v_[3].y});
  return {right - left,
          top - bottom,
          {(left + right) * half, (bottom + top) * half}};
}

void alekseev::Complexquad::move(const point_t &p) {
  const point_t c = center();
  move(p.x - c.x, p.y - c.y);
}

void alekseev::Complexquad::move(double dx, double dy) {
  for (size_t i = 0; i < VERTEX_COUNT; ++i) {
    v_[i].x += dx;
    v_[i].y += dy;
  }
}

void alekseev::Complexquad::scale(double k) {
  if (k <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  const point_t c = center();
  for (size_t i = 0; i < VERTEX_COUNT; ++i) {
    v_[i].x = c.x + (v_[i].x - c.x) * k;
    v_[i].y = c.y + (v_[i].y - c.y) * k;
  }
}
