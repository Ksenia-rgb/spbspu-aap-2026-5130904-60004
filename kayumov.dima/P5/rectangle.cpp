#include "rectangle.hpp"
#include <stdexcept>

kayumov::Rectangle::Rectangle(double width, double height, const point_t& pos) :
  rect_{ width, height, pos }
{
  if (width <= 0.0 || height <= 0.0) {
    throw std::invalid_argument("Rectangle dimensions must be positive");
  }
}

kayumov::Rectangle::Rectangle(const point_t& bottomLeft, const point_t& topRight) :
  rect_{
    topRight.x - bottomLeft.x,
    topRight.y - bottomLeft.y,
    { (bottomLeft.x + topRight.x) / 2.0, (bottomLeft.y + topRight.y) / 2.0 }
  }
{
  if (rect_.width <= 0.0 || rect_.height <= 0.0) {
    throw std::invalid_argument("Invalid corner coordinates for Rectangle");
  }
}

double kayumov::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

kayumov::rectangle_t kayumov::Rectangle::getFrameRect() const
{
  return rect_;
}

void kayumov::Rectangle::move(const point_t& pos)
{
  rect_.pos = pos;
}

void kayumov::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void kayumov::Rectangle::scale(double factor)
{
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  rect_.width *= factor;
  rect_.height *= factor;
}
