#include "rectangle.hpp"
#include "base-types.hpp"
#include "shape.hpp"
#include <stdexcept>

namespace maldonado
{
  namespace
  {
    const double k_zero = 0.0;
  }

  Rectangle::Rectangle(double width, double height, const point_t &pos):
    width_(width),
    height_(height),
    pos_(pos)
  {
    if (width_ <= k_zero || height_ <= k_zero)
    {
      throw std::invalid_argument("invalid rectangle");
    }
  }

  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return {width_, height_, pos_};
  }

  void Rectangle::move(const point_t &p)
  {
    pos_ = p;
  }

  void Rectangle::move(double dx, double dy)
  {
    pos_.x += dx;
    pos_.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= k_zero)
    {
      throw std::invalid_argument("invalid scale");
    }
    width_ *= k;
    height_ *= k;
  }

  Shape *Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
