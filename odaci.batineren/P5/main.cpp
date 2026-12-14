#include <exception>
#include <iostream>
#include "../common/polygon.hpp"
#include "../common/rectangle.hpp"
#include "../common/regular.hpp"
#include "../common/shape-utils.hpp"

int main()
{
  try
  {
    const odaci::point_t regular_center = {6, 3};
    const odaci::point_t regular_vertex = {8, 3};
    const std::size_t vertex_count = 5;
    odaci::Rectangle rectangle({4, 2, {2, 1}});
    odaci::Polygon polygon({{0.0, 0.0}, {4, 0.0}, {3, 3}, {0.0, 2}});
    odaci::Regular regular(regular_center, regular_vertex, vertex_count);
    odaci::Shape* const shapes[] = {&rectangle, &polygon, &regular};
    return odaci::demonstrate(std::cin, std::cout, shapes, sizeof(shapes) / sizeof(*shapes));
  }
  catch (const std::exception& error)
  {
    std::cerr << error.what() << '\n';
    return 1;
  }
}
