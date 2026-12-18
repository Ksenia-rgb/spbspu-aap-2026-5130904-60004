#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "shape.hpp"

namespace sierra
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(point_t left_bottom, point_t right_top);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t to) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;

  private:
    point_t left_bottom_;
    point_t right_top_;
  };
}

#endif
