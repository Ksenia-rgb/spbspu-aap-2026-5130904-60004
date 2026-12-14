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

  CompositeShape shapes;
  try {
    Rectangle rect1(point_t{1.0, 1.0}, 4.0, 2.0);
    Rectangle rect2(point_t{-2.0, 0.0}, 3.0, 3.0);
    Circle circle(point_t{5.0, 5.0}, 2.0);
    Diamond diamond(point_t{0.0, -4.0}, 6.0, 4.0);

    shapes.append(rect1);
    shapes.append(circle);
    shapes.preappend(diamond);
    shapes.add(1, rect2);
  } catch (const std::exception &e) {
    std::cerr << "error: " << e.what() << '\n';
    return 1;
  }

  CompositeShape copy(shapes);
  CompositeShape moved(std::move(copy));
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
