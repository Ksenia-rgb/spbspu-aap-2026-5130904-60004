#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/xquare.hpp"
#include "composite-shape.hpp"

namespace ryabchikov
{
  void printShapes(const CompositeShape &shapes)
  {
    double total_area = 0;
    rectangle_t all{0, 0, {0, 0}};

    for (size_t i = 0; i < shapes.size(); ++i)
    {
      const double area = shapes.get(i).getArea();
      const rectangle_t frame = shapes.get(i).getFrameRect();
      std::cout << "Shape " << i + 1 << ": area " << area << ", frame: ";
      printFrame(frame);
      total_area += area;
      if (i == 0)
      {
        all = frame;
      }
      else
      {
        all = joinFrames(all, frame);
      }
    }

    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Frame of all shapes: ";
    printFrame(all);
  }

  void scaleAll(CompositeShape &shapes, point_t point, double k)
  {
    for (size_t i = 0; i < shapes.size(); ++i)
    {
      scaleRelative(shapes.get(i), point, k);
    }
  }
}

int main()
{
  using namespace ryabchikov;

  try
  {
    CompositeShape shapes;
    shapes.append(Rectangle({0, 0}, {4, 2}));
    shapes.append(Diamond({2, -3}, 4, 2));
    shapes.add(Xquare({-3, 3}, 2), 1);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Before scaling:\n";
    printShapes(shapes);

    std::cout << "Enter point x, y and coefficient k:\n";
    point_t point{0, 0};
    double k = 0;
    if (!(std::cin >> point.x >> point.y >> k))
    {
      throw std::invalid_argument("wrong input: expected three numbers");
    }
    if (k <= 0)
    {
      throw std::invalid_argument("scale coefficient must be positive");
    }

    scaleAll(shapes, point, k);
    std::cout << "After scaling:\n";
    printShapes(shapes);
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
