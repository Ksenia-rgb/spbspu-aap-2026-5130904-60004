#include <cstddef>
#include <iostream>

#include "complexquad.hpp"
#include "concave.hpp"
#include "rectangle.hpp"
#include "shape-utils.hpp"
#include "shape.hpp"

namespace
{
  using namespace alekseev;

  void printAll(const Shape * const * shapes, size_t n, const char * title)
  {
    std::cout << title << "\n";
    double total = 0.0;
    rectangle_t frame = shapes[0]->getFrameRect();
    for (size_t i = 0; i < n; ++i) {
      printShapeInfo(std::cout, *shapes[i], i);
      total += shapes[i]->getArea();
      frame = mergeFrames(frame, shapes[i]->getFrameRect());
    }
    std::cout << "  total area = " << total << "\n  total frame: ";
    printFrame(std::cout, frame);
    std::cout << "\n";
  }

  void scaleAll(Shape * const * shapes, size_t n, const point_t & p, double k)
  {
    for (size_t i = 0; i < n; ++i) {
      scaleAtPoint(*shapes[i], p, k);
    }
  }
}

int main()
{
  using namespace alekseev;
  const size_t n = 3;
  Shape * shapes[n] = {nullptr, nullptr, nullptr};
  try {
    shapes[0] = new Rectangle({1.0, 2.0}, 4.0, 2.0);
    shapes[1] = new Concave({-5.0, 0.0}, {-1.0, 1.0}, {-4.0, 1.0}, {-5.0, 4.0});
    shapes[2] = new Complexquad({6.0, 0.0}, {10.0, 3.0}, {10.0, 0.0}, {6.0, 3.0});
  } catch (const std::exception & e) {
    std::cerr << "error: " << e.what() << "\n";
    for (Shape * s: shapes) {
      delete s;
    }
    return 1;
  }

  printAll(shapes, n, "Before scaling:");

  point_t p = {0.0, 0.0};
  double k = 0.0;
  int code = 0;
  std::cout << "Enter scaling point (x y) and factor: ";
  if (!(std::cin >> p.x >> p.y >> k)) {
    std::cerr << "error: invalid input\n";
    code = 1;
  } else if (k <= 0.0) {
    std::cerr << "error: scale factor must be positive\n";
    code = 1;
  } else {
    scaleAll(shapes, n, p, k);
    printAll(shapes, n, "After scaling:");
  }

  for (Shape * s: shapes) {
    delete s;
  }
  return code;
}
