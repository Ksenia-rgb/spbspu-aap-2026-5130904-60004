#ifndef CONCAVE_HPP
#define CONCAVE_HPP
#include "shape.hpp"

namespace zabrodotsky {
class Concave : public Shape {
public:
  Concave(const point_t &a, const point_t &b, const point_t &c,
          const point_t &d);
  double getArea() const override;
  rectangle_t getFrameRect() const override;
  void move(const point_t &pos) override;
  void move(double dx, double dy) override;
  void scale(double k) override;

private:
  point_t a_, b_, c_, d_;
};
} // namespace zabrodotsky
#endif
