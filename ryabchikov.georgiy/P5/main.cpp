#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include "../common/diamond.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/xquare.hpp"

namespace ryabchikov
{
  void printShapes(Shape *const *shapes, size_t count)
  {
    double total_area = 0;
    rectangle_t all{0, 0, {0, 0}};

    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();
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

  void scaleAll(Shape *const *shapes, size_t count, point_t point, double k)
  {
    for (size_t i = 0; i < count; ++i)
    {
      scaleRelative(*shapes[i], point, k);
    }
  }
}

int main()
{
  using namespace ryabchikov;

  try
  {
    Rectangle rectangle({0, 0}, {4, 2});
    Xquare xquare({-3, 3}, 2);
    Diamond diamond({2, -3}, 4, 2);

    const size_t count = 3;
    Shape *shapes[count] = {&rectangle, &xquare, &diamond};

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Before scaling:\n";
    printShapes(shapes, count);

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

    scaleAll(shapes, count, point, k);
    std::cout << "After scaling:\n";
    printShapes(shapes, count);
  }
  catch (const std::invalid_argument &e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
