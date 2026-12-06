#include "rectangle.hpp"
#include <stdexcept>

sierra::Rectangle::Rectangle(point_t leftBottom, point_t rightTop):
  leftBottom_(leftBottom),
  rightTop_(rightTop)
{
  if (leftBottom.x >= rightTop.x || leftBottom.y >= rightTop.y)
  {
    throw std::invalid_argument("Rectangle: wrong corners");
  }
}

double sierra::Rectangle::getArea() const
{
  return (rightTop_.x - leftBottom_.x) * (rightTop_.y - leftBottom_.y);
}

sierra::rectangle_t sierra::Rectangle::getFrameRect() const
{
  const double width = rightTop_.x - leftBottom_.x;
  const double height = rightTop_.y - leftBottom_.y;
  const point_t center = {(leftBottom_.x + rightTop_.x) / 2, (leftBottom_.y + rightTop_.y) / 2};
  return {width, height, center};
}

void sierra::Rectangle::move(point_t to)
{
  const point_t center = getFrameRect().pos;
  move(to.x - center.x, to.y - center.y);
}

void sierra::Rectangle::move(double dx, double dy)
{
  leftBottom_.x += dx;
  leftBottom_.y += dy;
  rightTop_.x += dx;
  rightTop_.y += dy;
}

void sierra::Rectangle::scale(double k)
{
  if (k <= 0)
  {
    throw std::invalid_argument("Rectangle: scale must be positive");
  }
  const point_t center = getFrameRect().pos;
  leftBottom_.x = center.x + (leftBottom_.x - center.x) * k;
  leftBottom_.y = center.y + (leftBottom_.y - center.y) * k;
  rightTop_.x = center.x + (rightTop_.x - center.x) * k;
  rightTop_.y = center.y + (rightTop_.y - center.y) * k;
}
