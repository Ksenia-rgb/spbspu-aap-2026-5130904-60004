#include "rectangle.hpp"
#include "shape-utils.hpp"

odaci::Rectangle::Rectangle(const rectangle_t& frame):
  frame_(frame)
{
  requirePositive(frame.width);
  requirePositive(frame.height);
}

double odaci::Rectangle::getArea() const
{
  return frame_.width * frame_.height;
}

odaci::rectangle_t odaci::Rectangle::getFrameRect() const
{
  return frame_;
}

void odaci::Rectangle::move(const point_t& pos)
{
  frame_.pos = pos;
}

void odaci::Rectangle::move(double dx, double dy)
{
  move({frame_.pos.x + dx, frame_.pos.y + dy});
}

void odaci::Rectangle::scale(double factor)
{
  requirePositive(factor);
  frame_.width *= factor;
  frame_.height *= factor;
}

std::unique_ptr< odaci::CloneableShape > odaci::Rectangle::clone() const
{
  return std::make_unique< Rectangle >(*this);
}
