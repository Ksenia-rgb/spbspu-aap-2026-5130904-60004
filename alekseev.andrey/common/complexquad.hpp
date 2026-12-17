#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP

#include <cstddef>
#include "shape.hpp"

namespace alekseev
{
  class Complexquad final: public Shape
  {
  public:
    Complexquad(const point_t & a, const point_t & b, const point_t & c, const point_t & d);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    static constexpr size_t vertexCount_ = 4;
    point_t v_[vertexCount_];

    point_t center() const;
  };
}

#endif
