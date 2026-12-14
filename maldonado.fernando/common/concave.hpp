#ifndef CONCAVE_HPP
#define CONCAVE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace maldonado
{
  struct Concave: Shape
  {
    Concave(const point_t &a, const point_t &b, const point_t &c, const point_t &d);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t &p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape *clone() const override;

  private:
    point_t a_;
    point_t b_;
    point_t c_;
    point_t d_;

    point_t getCenter() const;
  };
}

#endif
