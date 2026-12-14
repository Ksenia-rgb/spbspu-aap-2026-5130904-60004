#include <cstddef>
#include <exception>
#include <iostream>
#include <utility>

#include "../common/base-types.hpp"
#include "../common/circle.hpp"
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "composite-shape.hpp"

namespace {
  using ermolaeva::CompositeShape;
  using ermolaeva::rectangle_t;

  void printFrame(std::ostream &out, const rectangle_t &r)
  {
    out << "frame: center (" << r.pos.x << ", " << r.pos.y << "), width " << r.width << ", height " << r.height << '\n';
  }

  void printInfo(std::ostream &out, const CompositeShape &shapes)
  {
    for (size_t i = 0; i < shapes.size(); ++i) {
      out << "shape " << i << ": area " << shapes.at(i).getArea() << ", ";
      printFrame(out, shapes.at(i).getFrameRect());
    }
    out << "total area: " << shapes.getArea() << '\n';
    out << "total ";
    printFrame(out, shapes.getFrameRect());
  }
}

int main()
{
  using namespace ermolaeva;
  const point_t rect_pos = {1.0, 1.0};
  const double rect_width = 4.0;
  const double rect_height = 2.0;
  const point_t circle_pos = {5.0, 5.0};
  const double circle_radius = 2.0;
  const point_t diamond_pos = {0.0, -4.0};
  const double diamond_hor = 6.0;
  const double diamond_ver = 4.0;

  CompositeShape shapes;
  try {
    const Rectangle rect1(rect_pos, rect_width, rect_height);
    const Circle circle(circle_pos, circle_radius);
    const Diamond diamond(diamond_pos, diamond_hor, diamond_ver);

    shapes.append(circle);
    shapes.preappend(diamond);
    shapes.add(1, rect1);
  } catch (const std::exception &e) {
    std::cerr << "error: " << e.what() << '\n';
    return 1;
  }

  CompositeShape copy(shapes);
  const CompositeShape moved(std::move(copy));
  shapes = moved;

  std::cout << "Before scaling:\n";
  printInfo(std::cout, shapes);

  std::cout << "Enter scaling point (x y) and factor k: ";
  point_t p;
  double k = 0.0;
  if (!(std::cin >> p.x >> p.y >> k)) {
    std::cerr << "error: invalid input\n";
    return 1;
  }
  if (k <= 0.0) {
    std::cerr << "error: scale factor must be positive\n";
    return 1;
  }

  try {
    for (size_t i = 0; i < shapes.size(); ++i) {
      isoScale(shapes.at(i), p, k);
    }
  } catch (const std::exception &e) {
    std::cerr << "error: " << e.what() << '\n';
    return 1;
  }

  std::cout << "After scaling:\n";
  printInfo(std::cout, shapes);
  return 0;
}
