#ifndef COMPLEXQUAD
#define COMPLEXQUAD

#include "base-types.hpp"
#include "shape.hpp"

namespace serdyukov {
  class Complexquad: public Shape {
  private:
    point_t center_;

    double distA_;
    double distB_;
    double distC_;
    double distD_;

    double angle1_;
    double angle2_;

  public:
    Complexquad(const point_t& center, double dist_a, double dist_b, double dist_c, double dist_d, double angle1,
        double angle2);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& point) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
  };
}
#endif
