#ifndef POLYGON_HPP
#define POLYGON_HPP

#include <initializer_list>
#include <vector>
#include "cloneable-shape.hpp"

namespace odaci
{
  class Polygon: public CloneableShape
  {
  public:
    std::unique_ptr< CloneableShape > clone() const override;
    explicit Polygon(std::initializer_list< point_t > vertices);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& pos) override;
    void move(double dx, double dy) override;
    void scale(double factor) override;

  protected:
    explicit Polygon(std::vector< point_t > vertices);

  private:
    std::vector< point_t > vertices_;
    point_t center_;
    double area_;
  };
}

#endif
