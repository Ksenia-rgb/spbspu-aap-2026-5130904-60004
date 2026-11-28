#include "complexquad.hpp"
#include "rectangle.hpp"
#include "triangle.hpp"

#include <cstddef>
#include <iostream>
#include <stdexcept>

using namespace dorofeev;

namespace {
  const size_t shapeCount = 3;

  rectangle_t getOverallFrame(Shape * const * shapes, size_t count)
  {
    const rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / 2;
    double maxX = first.pos.x + first.width / 2;
    double minY = first.pos.y - first.height / 2;
    double maxY = first.pos.y + first.height / 2;
    for (size_t i = 1; i < count; ++i) {
      const rectangle_t frame = shapes[i]->getFrameRect();
      const double left = frame.pos.x - frame.width / 2;
      const double right = frame.pos.x + frame.width / 2;
      const double bottom = frame.pos.y - frame.height / 2;
      const double top = frame.pos.y + frame.height / 2;
      if (left < minX) {
        minX = left;
      }
      if (right > maxX) {
        maxX = right;
      }
      if (bottom < minY) {
        minY = bottom;
      }
      if (top > maxY) {
        maxY = top;
      }
    }
    return {maxX - minX, maxY - minY, {(minX + maxX) / 2, (minY + maxY) / 2}};
  }

  void printFrame(const rectangle_t & frame)
  {
    std::cout << "Width: " << frame.width << "\n";
    std::cout << "Height: " << frame.height << "\n";
    std::cout << "Center: (" << frame.pos.x << "," << frame.pos.y << ")\n";
  }

  void printReport(Shape * const * shapes, size_t count)
  {
    double totalArea = 0.0;
    for (size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      totalArea += area;
      std::cout << "Area: " << area << "\n";
      printFrame(shapes[i]->getFrameRect());
    }
    std::cout << "Total area: " << totalArea << "\n";
    std::cout << "Overall frame:\n";
    printFrame(getOverallFrame(shapes, count));
  }

  void scaleAll(Shape ** shapes, size_t count, const point_t & p, double coefficient)
  {
    for (size_t i = 0; i < count; ++i) {
      const rectangle_t before = shapes[i]->getFrameRect();
      shapes[i]->move(p);
      const rectangle_t after = shapes[i]->getFrameRect();
      const double dx = after.pos.x - before.pos.x;
      const double dy = after.pos.y - before.pos.y;
      shapes[i]->scale(coefficient);
      shapes[i]->move(-coefficient * dx, -coefficient * dy);
    }
  }
}

int main()
{
  Shape * shapes[shapeCount] = {nullptr, nullptr, nullptr};
  int result = 0;
  try {
    shapes[0] = new Rectangle(6.0, 4.0, point_t{2.0, 3.0});
    shapes[1] = new Triangle(point_t{0.0, 0.0}, point_t{6.0, 0.0}, point_t{0.0, 6.0});
    shapes[2] = new Complexquad(point_t{0.0, 0.0}, point_t{4.0, 4.0}, point_t{4.0, 0.0}, point_t{0.0, 4.0});

    std::cout << "Before scaling:\n";
    printReport(shapes, shapeCount);

    point_t scalePoint = {0.0, 0.0};
    std::cout << "Enter scaling point (x y): ";
    if (!(std::cin >> scalePoint.x >> scalePoint.y)) {
      throw std::invalid_argument("Invalid point");
    }
    double coefficient = 0.0;
    std::cout << "Enter scale coefficient: ";
    if (!(std::cin >> coefficient) || coefficient <= 0) {
      throw std::invalid_argument("Scale coefficient must be positive");
    }

    scaleAll(shapes, shapeCount, scalePoint, coefficient);

    std::cout << "\nAfter scaling:\n";
    printReport(shapes, shapeCount);
  } catch (const std::exception & e) {
    std::cerr << "Error: " << e.what() << "\n";
    result = 1;
  }
  for (size_t i = 0; i < shapeCount; ++i) {
    delete shapes[i];
  }
  return result;
}
