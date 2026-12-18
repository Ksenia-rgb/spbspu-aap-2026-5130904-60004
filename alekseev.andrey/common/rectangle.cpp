#include "rectangle.hpp"

#include <stdexcept>

alekseev::Rectangle::Rectangle(const point_t & center, double width, double height):
  pos_(center),
  width_(width),
  height_(height)
{
  if (width <= 0.0 || height <= 0.0) {
    throw std::invalid_argument("Rectangle sides must be positive");
  }
}

alekseev::Shape * alekseev::Rectangle::clone() const
{
  return new Rectangle(*this);
}

double alekseev::Rectangle::getArea() const
{
  return width_ * height_;
}

alekseev::rectangle_t alekseev::Rectangle::getFrameRect() const
{
  return {width_, height_, pos_};
}

void alekseev::Rectangle::move(const point_t & p)
{
  pos_ = p;
}

void alekseev::Rectangle::move(double dx, double dy)
{
  pos_.x += dx;
  pos_.y += dy;
}

void alekseev::Rectangle::scale(double k)
{
  if (k <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  width_ *= k;
  height_ *= k;
}
