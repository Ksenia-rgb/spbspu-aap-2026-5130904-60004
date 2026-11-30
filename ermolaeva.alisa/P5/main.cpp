#include "base-types.hpp"
#include "circle.hpp"
#include "diamond.hpp"
#include "rectangle.hpp"
#include "shape.hpp"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace ermolaeva {
void isoScale(Shape *const *shapes, size_t size, const point_t &p, double k) {
  if (k <= 0.0) {
    throw std::invalid_argument("scale factor must be positive");
  }
  for (size_t i = 0; i < size; ++i) {
    point_t c = shapes[i]->getFrameRect().pos;
    shapes[i]->move(p);
    shapes[i]->move((c.x - p.x) * k, (c.y - p.y) * k);
    shapes[i]->scale(k);
  }
}

rectangle_t getTotalFrame(Shape *const *shapes, size_t size) {
  rectangle_t f = shapes[0]->getFrameRect();
  double left = f.pos.x - f.width / 2.0;
  double right = f.pos.x + f.width / 2.0;
  double bottom = f.pos.y - f.height / 2.0;
  double top = f.pos.y + f.height / 2.0;
  for (size_t i = 1; i < size; ++i) {
    f = shapes[i]->getFrameRect();
    left = std::min(left, f.pos.x - f.width / 2.0);
    right = std::max(right, f.pos.x + f.width / 2.0);
    bottom = std::min(bottom, f.pos.y - f.height / 2.0);
    top = std::max(top, f.pos.y + f.height / 2.0);
  }
  return {
      right - left, top - bottom, {(left + right) / 2.0, (bottom + top) / 2.0}};
}

void printFrame(const rectangle_t &r) {
  std::cout << "width=" << r.width << " height=" << r.height;
  std::cout << " pos=(" << r.pos.x << ", " << r.pos.y << ")\n";
}

void printInfo(Shape *const *shapes, size_t size) {
  double total = 0.0;
  for (size_t i = 0; i < size; ++i) {
    double area = shapes[i]->getArea();
    total += area;
    std::cout << "shape " << i + 1 << ": area=" << area << "; frame: ";
    printFrame(shapes[i]->getFrameRect());
  }
  std::cout << "total area=" << total << "\n";
  std::cout << "total frame: ";
  printFrame(getTotalFrame(shapes, size));
}
}

int main() {
  using namespace ermolaeva;
  constexpr size_t size = 4;
  Shape *shapes[size] = {nullptr, nullptr, nullptr, nullptr};
  try {
    shapes[0] = new Rectangle({1.0, 2.0}, 4.0, 2.0);
    shapes[1] = new Rectangle({-3.0, -1.0}, {-1.0, 3.0});
    shapes[2] = new Circle({5.0, 5.0}, 1.5);
    shapes[3] = new Diamond({0.0, -4.0}, 6.0, 3.0);
  } catch (const std::exception &e) {
    std::cerr << "error: " << e.what() << "\n";
    for (size_t i = 0; i < size; ++i) {
      delete shapes[i];
    }
    return 1;
  }

  int code = 0;
  point_t p = {0.0, 0.0};
  double k = 0.0;
  std::cin >> p.x >> p.y >> k;
  if (!std::cin) {
    std::cerr << "error: invalid input\n";
    code = 1;
  } else {
    try {
      std::cout << "before scaling:\n";
      printInfo(shapes, size);
      isoScale(shapes, size, p, k);
      std::cout << "after scaling:\n";
      printInfo(shapes, size);
    } catch (const std::exception &e) {
      std::cerr << "error: " << e.what() << "\n";
      code = 1;
    }
  }
  for (size_t i = 0; i < size; ++i) {
    delete shapes[i];
  }
  return code;
}
