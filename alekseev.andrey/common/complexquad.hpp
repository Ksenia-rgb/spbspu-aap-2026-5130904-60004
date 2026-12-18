#ifndef COMPLEXQUAD_HPP
#define COMPLEXQUAD_HPP

#include <cstddef>
#include "shape.hpp"

namespace alekseev {
  class Complexquad final: public Shape {
  public:
    Complexquad(const point_t & a, const point_t & b, const point_t & c, const point_t & d);

    Shape * clone() const override;
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t & p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;

  private:
    static constexpr size_t VERTEX_COUNT = 4;
    point_t v_[VERTEX_COUNT];

    point_t center() const;
  };
}

#endif
