#include "../common/bubble.hpp"
#include <cstddef>
#include <iostream>
#include "../common/rectangle.hpp"
#include "../common/ring.hpp"
#include "../common/shape-utils.hpp"
#include <stdexcept>
#include "composite-shape.hpp"

namespace sierra
{
  void scaleAll(CompositeShape& shapes, point_t point, double k)
  {
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      scaleFromPoint(shapes.get(i), point, k);
    }
  }

  void printShapes(std::ostream& out, const CompositeShape& shapes)
  {
    double sum = 0.0;
    rectangle_t total = shapes.first().getFrameRect();
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      const double area = shapes.get(i).getArea();
      const rectangle_t frame = shapes.get(i).getFrameRect();
      sum += area;
      total = joinFrames(total, frame);
      out << "Shape " << i + 1 << ": area " << area << ", frame: ";
      printFrame(out, frame);
      out << "\n";
    }
    out << "Total area: " << sum << "\n";
    out << "Total frame: ";
    printFrame(out, total);
    out << "\n";
  }
}

int main()
{
  sierra::CompositeShape shapes;
  try
  {
    const sierra::point_t rect_left_bottom = {0.0, 0.0};
    const sierra::point_t rect_right_top = {4.0, 2.0};
    shapes.append(sierra::Rectangle(rect_left_bottom, rect_right_top));

    const sierra::point_t bubble_center = {6.0, 1.0};
    const double bubble_radius = 2.0;
    const sierra::point_t bubble_anchor = {7.0, 1.0};
    shapes.append(sierra::Bubble(bubble_center, bubble_radius, bubble_anchor));

    const sierra::point_t ring_center = {-3.0, 3.0};
    const double ring_outer = 2.0;
    const double ring_inner = 1.0;
    shapes.preappend(sierra::Ring(ring_center, ring_outer, ring_inner));
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  std::cout << "Before scaling:\n";
  sierra::printShapes(std::cout, shapes);

  sierra::point_t point = {0.0, 0.0};
  double k = 0.0;
  std::cout << "Enter point x, y and scale coefficient:\n";
  if (!(std::cin >> point.x >> point.y >> k))
  {
    std::cerr << "Error: wrong input\n";
    return 1;
  }
  if (k <= 0)
  {
    std::cerr << "Error: scale coefficient must be positive\n";
    return 1;
  }

  sierra::scaleAll(shapes, point, k);
  std::cout << "After scaling:\n";
  sierra::printShapes(std::cout, shapes);
  return 0;
}
