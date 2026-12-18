#ifndef BUBBLE_HPP
#define BUBBLE_HPP

#include "shape.hpp"

namespace sierra
{
  class Bubble: public Shape
  {
  public:
    Bubble(point_t circle_center, double radius, point_t anchor);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t to) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    point_t circle_center_;
    double radius_;
    point_t anchor_;
  };
}

#endif
