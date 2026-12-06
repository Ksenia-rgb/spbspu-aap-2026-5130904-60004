
#include "composite-shape.hpp"
#include "complexquad.hpp"
#include "rectangle.hpp"
#include "triangle.hpp"

#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <utility>

using namespace dorofeev;

namespace {
  constexpr double half = 2.0;

  constexpr double rectangle_width = 6.0;
  constexpr double rectangle_height = 4.0;
  constexpr double rectangle_center_x = 2.0;
  constexpr double rectangle_center_y = 3.0;

  constexpr double triangle_leg = 6.0;
  constexpr double quadrilateral_side = 4.0;

  rectangle_t getOverallFrame(const CompositeShape &composite)
  {
    const rectangle_t first = composite.at(0).getFrameRect();

    double min_x = first.pos.x - first.width / half;
    double max_x = first.pos.x + first.width / half;
    double min_y = first.pos.y - first.height / half;
    double max_y = first.pos.y + first.height / half;

    for (std::size_t i = 1; i < composite.size(); ++i) {
      const rectangle_t frame = composite.at(i).getFrameRect();

      const double left = frame.pos.x - frame.width / half;
      const double right = frame.pos.x + frame.width / half;
      const double bottom = frame.pos.y - frame.height / half;
      const double top = frame.pos.y + frame.height / half;

      if (left < min_x) {
        min_x = left;
      }
      if (right > max_x) {
        max_x = right;
      }
      if (bottom < min_y) {
        min_y = bottom;
      }
      if (top > max_y) {
        max_y = top;
      }
    }

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / half, (min_y + max_y) / half}};
  }

  void printFrame(const rectangle_t &frame)
  {
    std::cout << "Width: " << frame.width << "\n";
    std::cout << "Height: " << frame.height << "\n";
    std::cout << "Center: (" << frame.pos.x << "," << frame.pos.y << ")\n";
  }

  void printReport(const CompositeShape &composite)
  {
    double total_area = 0.0;

    for (std::size_t i = 0; i < composite.size(); ++i) {
      const Shape &shape = composite.at(i);
      const double area = shape.getArea();
      total_area += area;

      std::cout << "Area: " << area << "\n";
      printFrame(shape.getFrameRect());
    }

    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Overall frame:\n";
    printFrame(getOverallFrame(composite));
  }

  void scaleAll(CompositeShape &composite, const point_t &scale_point, double coefficient)
  {
    for (std::size_t i = 0; i < composite.size(); ++i) {
      Shape &shape = composite.at(i);

      const rectangle_t before = shape.getFrameRect();

      shape.move(scale_point);
      const rectangle_t after = shape.getFrameRect();

      const double dx = after.pos.x - before.pos.x;
      const double dy = after.pos.y - before.pos.y;

      shape.scale(coefficient);
      shape.move(-coefficient * dx, -coefficient * dy);
    }
  }
}

int main()
{
  CompositeShape composite;

  Rectangle rectangle(rectangle_width, rectangle_height, point_t{rectangle_center_x, rectangle_center_y});

  Triangle triangle(point_t{0.0, 0.0}, point_t{triangle_leg, 0.0}, point_t{0.0, triangle_leg});

  Complexquad quadrilateral(point_t{0.0, 0.0}, point_t{quadrilateral_side, quadrilateral_side},
      point_t{quadrilateral_side, 0.0}, point_t{0.0, quadrilateral_side});

  composite.append(rectangle);
  composite.append(triangle);
  composite.append(quadrilateral);

  std::cout << "CompositeShape size: " << composite.size() << "\n";
  std::cout << "First shape area: " << composite.first().getArea() << "\n";
  std::cout << "Second shape area: " << composite.at(1).getArea() << "\n";
  std::cout << "Last shape area: " << composite.last().getArea() << "\n";

  composite.remove(1);

  std::cout << "After remove(1):\n";
  std::cout << "Size: " << composite.size() << "\n";
  std::cout << "First shape area: " << composite.first().getArea() << "\n";
  std::cout << "Last shape area: " << composite.last().getArea() << "\n";

  CompositeShape copied(composite);

  std::cout << "Copied size: " << copied.size() << "\n";
  std::cout << "Copied first area: " << copied.first().getArea() << "\n";

  copied.remove(0);

  std::cout << "Original size: " << composite.size() << "\n";
  std::cout << "Copied size after remove: " << copied.size() << "\n";

  CompositeShape moved(std::move(composite));

  std::cout << "Moved size: " << moved.size() << "\n";
  std::cout << "Original size after move: " << composite.size() << "\n";

  CompositeShape assigned;
  assigned = moved;

  std::cout << "Assigned size: " << assigned.size() << "\n";
  std::cout << "Assigned first area: " << assigned.first().getArea() << "\n";

  CompositeShape move_assigned;
  move_assigned = std::move(assigned);

  std::cout << "Move-assigned size: " << move_assigned.size() << "\n";
  std::cout << "Assigned size after move: " << assigned.size() << "\n";

  CompositeShape methods_test;

  methods_test.preappend(rectangle);
  methods_test.add(1, triangle);
  methods_test.append(quadrilateral);

  std::cout << "Methods test size: " << methods_test.size() << "\n";
  std::cout << "Element at 1: " << methods_test.get(1).getArea() << "\n";

  methods_test.dropFirst();
  std::cout << "After dropFirst: " << methods_test.size() << "\n";

  methods_test.dropLast();
  std::cout << "After dropLast: " << methods_test.size() << "\n";

  methods_test.clear();
  std::cout << "After clear: " << methods_test.size() << "\n";
  std::cout << "Empty: " << methods_test.empty() << "\n";

  CompositeShape empty_test;

  try {
    empty_test.at(0);
  } catch (const std::out_of_range &e) {
    std::cout << "at(0): exception caught\n";
  }

  try {
    empty_test.remove(0);
  } catch (const std::out_of_range &e) {
    std::cout << "remove(0): exception caught\n";
  }

  try {
    empty_test.first();
  } catch (const std::out_of_range &e) {
    std::cout << "first(): exception caught\n";
  }

  try {
    empty_test.last();
  } catch (const std::out_of_range &e) {
    std::cout << "last(): exception caught\n";
  }

  CompositeShape demo;

  demo.append(rectangle);
  demo.append(triangle);
  demo.append(quadrilateral);

  try {
    std::cout << "Before scaling:\n";
    printReport(demo);

    point_t scale_point = {0.0, 0.0};
    std::cout << "Enter scaling point (x y): ";

    if (!(std::cin >> scale_point.x >> scale_point.y)) {
      throw std::invalid_argument("Invalid point");
    }

    double coefficient = 0.0;

    std::cout << "Enter scale coefficient: ";

    if (!(std::cin >> coefficient) || coefficient <= 0.0) {
      throw std::invalid_argument("Scale coefficient must be positive");
    }

    scaleAll(demo, scale_point, coefficient);

    std::cout << "\nAfter scaling:\n";
    printReport(demo);
  } catch (const std::exception &e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}

