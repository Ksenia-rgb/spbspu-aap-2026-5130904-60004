#include "concave.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include "shape-utils.hpp"

alekseev::Concave::Concave(const point_t & a, const point_t & b, const point_t & c, const point_t & d):
  v_{a, b, c, d},
  reflex_(0)
{
  bool positive[VERTEX_COUNT] = {false, false, false, false};
  size_t positives = 0;
  const size_t prevOffset = VERTEX_COUNT - 1;
  for (size_t i = 0; i < VERTEX_COUNT; ++i) {
    const point_t & prev = v_[(i + prevOffset) % VERTEX_COUNT];
    const point_t & next = v_[(i + 1) % VERTEX_COUNT];
    const double turn = crossProduct(prev, v_[i], next);
    if (turn == 0.0) {
      throw std::invalid_argument("Three consecutive vertices are collinear");
    }
    positive[i] = turn > 0.0;
    positives += positive[i] ? 1 : 0;
  }
  if (positives == 0 || positives == VERTEX_COUNT) {
    throw std::invalid_argument("Quadrilateral is convex");
  }
  const size_t selfIntersectingTurns = 2;
  if (positives == selfIntersectingTurns) {
    throw std::invalid_argument("Quadrilateral is self-intersecting");
  }
  const bool minority = (positives == 1);
  for (size_t i = 0; i < VERTEX_COUNT; ++i) {
    if (positive[i] == minority) {
      reflex_ = i;
    }
  }
}

alekseev::Shape * alekseev::Concave::clone() const
{
  return new Concave(*this);
}

double alekseev::Concave::getArea() const
{
  const double half = 0.5;
  double sum = 0.0;
  for (size_t i = 0; i < VERTEX_COUNT; ++i) {
    const point_t & p = v_[i];
    const point_t & q = v_[(i + 1) % VERTEX_COUNT];
    sum += p.x * q.y - q.x * p.y;
  }
  return std::abs(sum) * half;
}

alekseev::rectangle_t alekseev::Concave::getFrameRect() const
{
  const double half = 0.5;
  const double left = std::min({v_[0].x, v_[1].x, v_[2].x, v_[3].x});
  const double right = std::max({v_[0].x, v_[1].x, v_[2].x, v_[3].x});
  const double bottom = std::min({v_[0].y, v_[1].y, v_[2].y, v_[3].y});
  const double top = std::max({v_[0].y, v_[1].y, v_[2].y, v_[3].y});
  return {right - left, top - bottom, {(left + right) * half, (bottom + top) * half}};
}

void alekseev::Concave::move(const point_t & p)
{
  move(p.x - v_[reflex_].x, p.y - v_[reflex_].y);
}

void alekseev::Concave::move(double dx, double dy)
{
  for (size_t i = 0; i < VERTEX_COUNT; ++i) {
    v_[i].x += dx;
    v_[i].y += dy;
  }
}

void alekseev::Concave::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  const point_t c = v_[reflex_];
  for (size_t i = 0; i < VERTEX_COUNT; ++i) {
    v_[i].x = c.x + (v_[i].x - c.x) * k;
    v_[i].y = c.y + (v_[i].y - c.y) * k;
  }
}
