#ifndef RING_HPP
#define RING_HPP

#include "shape.hpp"

namespace sierra
{
  class Ring: public Shape
  {
  public:
    Ring(point_t center, double outerRadius, double innerRadius);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t to) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    point_t center_;
    double outerRadius_;
    double innerRadius_;
  };
}

#endif
