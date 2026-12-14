#include "regular.hpp"
#include <cmath>
#include <stdexcept>
#include "shape-utils.hpp"

namespace
{
  std::vector< odaci::point_t > makeVertices(
      const odaci::point_t& center, const odaci::point_t& vertex, std::size_t count)
  {
    if (count < 3)
    {
      throw std::invalid_argument("At least three vertices are required");
    }
    const double dx = vertex.x - center.x;
    const double dy = vertex.y - center.y;
    odaci::requirePositive(std::hypot(dx, dy));
    const double step = 2 * std::acos(-1) / static_cast< double >(count);
    std::vector< odaci::point_t > vertices;
    vertices.reserve(count);
    for (std::size_t i = 0; i < count; ++i)
    {
      const double angle = step * static_cast< double >(i);
      const double cosine = std::cos(angle);
      const double sine = std::sin(angle);
      vertices.push_back({center.x + dx * cosine - dy * sine, center.y + dx * sine + dy * cosine});
    }
    return vertices;
  }
}

odaci::Regular::Regular(const point_t& center, const point_t& vertex, std::size_t count):
  Polygon(makeVertices(center, vertex, count))
{}

std::unique_ptr< odaci::CloneableShape > odaci::Regular::clone() const
{
  return std::make_unique< Regular >(*this);
}
