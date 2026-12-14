#include "polygon.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
#include "shape-utils.hpp"

odaci::Polygon::Polygon(std::initializer_list< point_t > vertices):
  Polygon(std::vector< point_t >(vertices))
{}

odaci::Polygon::Polygon(std::vector< point_t > vertices):
  vertices_(std::move(vertices)),
  center_{0.0, 0.0},
  area_(0.0)
{
  if (vertices_.size() < 3)
  {
    throw std::invalid_argument("At least three vertices are required");
  }
  const point_t origin = vertices_.front();
  double twice_area = 0.0;
  for (std::size_t i = 1; i + 1 < vertices_.size(); ++i)
  {
    const point_t first = {vertices_[i].x - origin.x, vertices_[i].y - origin.y};
    const point_t next = {vertices_[i + 1].x - origin.x, vertices_[i + 1].y - origin.y};
    const double cross = first.x * next.y - first.y * next.x;
    twice_area += cross;
    center_.x += (first.x + next.x) * cross;
    center_.y += (first.y + next.y) * cross;
  }
  if (twice_area == 0.0 || !std::isfinite(twice_area))
  {
    throw std::invalid_argument("Invalid polygon area");
  }
  center_.x = origin.x + center_.x / (3 * twice_area);
  center_.y = origin.y + center_.y / (3 * twice_area);
  area_ = std::abs(twice_area) / 2;
}

double odaci::Polygon::getArea() const
{
  return area_;
}

odaci::rectangle_t odaci::Polygon::getFrameRect() const
{
  double left = vertices_.front().x;
  double right = left;
  double bottom = vertices_.front().y;
  double top = bottom;
  for (const point_t& vertex : vertices_)
  {
    left = std::min(left, vertex.x);
    right = std::max(right, vertex.x);
    bottom = std::min(bottom, vertex.y);
    top = std::max(top, vertex.y);
  }
  return {right - left, top - bottom, {left + (right - left) / 2, bottom + (top - bottom) / 2}};
}

void odaci::Polygon::move(const point_t& pos)
{
  move(pos.x - center_.x, pos.y - center_.y);
}

void odaci::Polygon::move(double dx, double dy)
{
  for (point_t& vertex : vertices_)
  {
    vertex.x += dx;
    vertex.y += dy;
  }
  center_.x += dx;
  center_.y += dy;
}

void odaci::Polygon::scale(double factor)
{
  requirePositive(factor);
  for (point_t& vertex : vertices_)
  {
    vertex.x = center_.x + (vertex.x - center_.x) * factor;
    vertex.y = center_.y + (vertex.y - center_.y) * factor;
  }
  area_ *= factor * factor;
}

std::unique_ptr< odaci::CloneableShape > odaci::Polygon::clone() const
{
  return std::make_unique< Polygon >(*this);
}
