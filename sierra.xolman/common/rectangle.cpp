#include "rectangle.hpp"
#include <stdexcept>

sierra::Rectangle::Rectangle(point_t left_bottom, point_t right_top):
  left_bottom_(left_bottom),
  right_top_(right_top)
{
  if (left_bottom.x >= right_top.x || left_bottom.y >= right_top.y)
  {
    throw std::invalid_argument("Rectangle: wrong corners");
  }
}

double sierra::Rectangle::getArea() const
{
  return (right_top_.x - left_bottom_.x) * (right_top_.y - left_bottom_.y);
}

sierra::rectangle_t sierra::Rectangle::getFrameRect() const
{
  const double width = right_top_.x - left_bottom_.x;
  const double height = right_top_.y - left_bottom_.y;
  const point_t center = {(left_bottom_.x + right_top_.x) / 2, (left_bottom_.y + right_top_.y) / 2};
  return {width, height, center};
}

void sierra::Rectangle::move(point_t to)
{
  const point_t center = getFrameRect().pos;
  move(to.x - center.x, to.y - center.y);
}

void sierra::Rectangle::move(double dx, double dy)
{
  left_bottom_.x += dx;
  left_bottom_.y += dy;
  right_top_.x += dx;
  right_top_.y += dy;
}

void sierra::Rectangle::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("Rectangle: scale must be positive");
  }
  const point_t center = getFrameRect().pos;
  left_bottom_.x = center.x + (left_bottom_.x - center.x) * k;
  left_bottom_.y = center.y + (left_bottom_.y - center.y) * k;
  right_top_.x = center.x + (right_top_.x - center.x) * k;
  right_top_.y = center.y + (right_top_.y - center.y) * k;
}

sierra::Shape* sierra::Rectangle::clone() const
{
  return new Rectangle(*this);
}
