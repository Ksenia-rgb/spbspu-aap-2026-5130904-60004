#ifndef XSQUARE_HPP
#define XSQUARE_HPP

#include "shape.hpp"

namespace ibragimov
{
  class Xsquare: public Shape
  {
  public:
    Xsquare(double side, point_t pos);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t pos) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    double side_;
    point_t pos_;
  };
}

#endif
