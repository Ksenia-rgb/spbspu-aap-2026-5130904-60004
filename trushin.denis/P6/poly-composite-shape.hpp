#ifndef POLY_COMPOSITE_SHAPE_HPP
#define POLY_COMPOSITE_SHAPE_HPP
#include "../common/shape.hpp"
#include "composite-shape.hpp"
namespace trushin
{
  class PolyCompositeShape: public Shape, public CompositeShape
  {
  public:
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
    Shape* clone() const override;
  };
}
#endif
