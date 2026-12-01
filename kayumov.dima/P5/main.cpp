#include <iostream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include "rectangle.hpp"
#include "ellipse.hpp"
#include "triangle.hpp"

namespace kayumov {
  rectangle_t getTotalFrameRect(const Shape* const* shapes, size_t count)
  {
    if (count == 0) {
      return { 0.0, 0.0, { 0.0, 0.0 } };
    }

    rectangle_t first = shapes[0]->getFrameRect();
    double minX = first.pos.x - first.width / 2.0;
    double maxX = first.pos.x + first.width / 2.0;
    double minY = first.pos.y - first.height / 2.0;
    double maxY = first.pos.y + first.height / 2.0;

    for (size_t i = 1; i < count; ++i) {
      rectangle_t r = shapes[i]->getFrameRect();
      minX = std::min(minX, r.pos.x - r.width / 2.0);
      maxX = std::max(maxX, r.pos.x + r.width / 2.0);
      minY = std::min(minY, r.pos.y - r.height / 2.0);
      maxY = std::max(maxY, r.pos.y + r.height / 2.0);
    }

    return {
      maxX - minX,
      maxY - minY,
      { (minX + maxX) / 2.0, (minY + maxY) / 2.0 }
    };
  }

  void scaleAroundPoint(Shape* const* shapes, size_t count, const point_t& center, double factor)
  {
    if (factor <= 0.0) {
      throw std::invalid_argument("Scale factor must be positive");
    }

    for (size_t i = 0; i < count; ++i) {
      point_t initPos = shapes[i]->getFrameRect().pos;
      shapes[i]->move(center);
      point_t movedPos = shapes[i]->getFrameRect().pos;

      double dx = (initPos.x - movedPos.x) * factor;
      double dy = (initPos.y - movedPos.y) * factor;

      shapes[i]->scale(factor);
      shapes[i]->move(dx, dy);
    }
  }

  void printShapesInfo(std::ostream& out, const Shape* const* shapes, size_t count)
  {
    double totalArea = 0.0;
    for (size_t i = 0; i < count; ++i) {
      double area = shapes[i]->getArea();
      rectangle_t frame = shapes[i]->getFrameRect();
      totalArea += area;

      out << "Shape #" << (i + 1) << ": area = " << area
          << ", frame = [w: " << frame.width << ", h: " << frame.height
          << ", pos: (" << frame.pos.x << ", " << frame.pos.y << ")]\n";
    }

    rectangle_t totalFrame = getTotalFrameRect(shapes, count);
    out << "Total area = " << totalArea << "\n"
        << "Total frame = [w: " << totalFrame.width << ", h: " << totalFrame.height
        << ", pos: (" << totalFrame.pos.x << ", " << totalFrame.pos.y << ")]\n";
  }
}

int main()
{
  using namespace kayumov;

  try {
    Rectangle rect1(4.0, 2.0, { 1.0, 1.0 });
    Rectangle rect2({ -2.0, -3.0 }, { 0.0, 1.0 });
    Ellipse ellipse(3.0, 1.5, { 2.0, -1.0 });
    Triangle triangle({ 0.0, 0.0 }, { 3.0, 0.0 }, { 0.0, 4.0 });

    const size_t shapesCount = 4;
    Shape* shapes[shapesCount] = { &rect1, &rect2, &ellipse, &triangle };

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "=== BEFORE SCALING ===\n";
    printShapesInfo(std::cout, shapes, shapesCount);

    point_t scaleCenter{ 0.0, 0.0 };
    double factor = 1.0;

    if (!(std::cin >> scaleCenter.x >> scaleCenter.y >> factor)) {
      std::cerr << "Error: invalid input format\n";
      return 1;
    }

    if (factor <= 0.0) {
      std::cerr << "Error: scale factor must be positive\n";
      return 2;
    }

    scaleAroundPoint(shapes, shapesCount, scaleCenter, factor);

    std::cout << "\n=== AFTER SCALING ===\n";
    printShapesInfo(std::cout, shapes, shapesCount);
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  return 0;
}
