#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "cloneable-shape.hpp"

namespace odaci
{
  class Rectangle: public CloneableShape
  {
  public:
    std::unique_ptr< CloneableShape > clone() const override;
    explicit Rectangle(const rectangle_t& frame);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  private:
    rectangle_t frame_;
  };
}

#endif
