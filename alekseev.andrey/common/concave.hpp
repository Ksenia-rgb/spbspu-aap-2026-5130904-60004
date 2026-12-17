#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include "shape.hpp"
#include <cstddef>

namespace alekseev {
class Concave final : public Shape {
public:
  Concave(const point_t &a, const point_t &b, const point_t &c,
          const point_t &d);

  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t &p) override;
  void move(double dx, double dy) override;
  void scale(double k) override;

private:
  static constexpr size_t VERTEX_COUNT = 4;
  point_t v_[VERTEX_COUNT];
  size_t reflex_;
};
} // namespace alekseev

#endif
