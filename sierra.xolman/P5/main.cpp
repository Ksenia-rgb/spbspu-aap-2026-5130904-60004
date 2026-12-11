#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "bubble.hpp"
#include "rectangle.hpp"
#include "ring.hpp"

namespace sierra
{
  void scaleFromPoint(Shape& shape, point_t point, double k)
  {
    const point_t before = shape.getFrameRect().pos;
    shape.move(point);
    const point_t after = shape.getFrameRect().pos;
    const double dx = before.x - after.x;
    const double dy = before.y - after.y;
    shape.scale(k);
    shape.move(dx * k, dy * k);
  }

  void scaleAll(Shape** shapes, size_t count, point_t point, double k)
  {
    for (size_t i = 0; i < count; ++i)
    {
      scaleFromPoint(*shapes[i], point, k);
    }
  }

  rectangle_t getCommonFrame(Shape** shapes, size_t count)
  {
    rectangle_t frame = shapes[0]->getFrameRect();
    double left = frame.pos.x - frame.width / 2;
    double right = frame.pos.x + frame.width / 2;
    double bottom = frame.pos.y - frame.height / 2;
    double top = frame.pos.y + frame.height / 2;
    for (size_t i = 1; i < count; ++i)
    {
      frame = shapes[i]->getFrameRect();
      left = std::min(left, frame.pos.x - frame.width / 2);
      right = std::max(right, frame.pos.x + frame.width / 2);
      bottom = std::min(bottom, frame.pos.y - frame.height / 2);
      top = std::max(top, frame.pos.y + frame.height / 2);
    }
    return {right - left, top - bottom, {(left + right) / 2, (bottom + top) / 2}};
  }

  void printFrame(std::ostream& out, rectangle_t frame)
  {
    out << "width " << frame.width << ", height " << frame.height;
    out << ", center (" << frame.pos.x << ", " << frame.pos.y << ")";
  }

  void printShapes(std::ostream& out, Shape** shapes, size_t count)
  {
    double sum = 0.0;
    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      sum += area;
      out << "Shape " << i + 1 << ": area " << area << ", frame: ";
      printFrame(out, shapes[i]->getFrameRect());
      out << "\n";
    }
    out << "Total area: " << sum << "\n";
    out << "Total frame: ";
    printFrame(out, getCommonFrame(shapes, count));
    out << "\n";
  }

  void deleteShapes(Shape** shapes, size_t count)
  {
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
  }
}

int main()
{
  const size_t count = 3;
  sierra::Shape* shapes[count] = {};
  try
  {
    const sierra::point_t rect_left_bottom = {0.0, 0.0};
    const sierra::point_t rect_right_top = {4.0, 2.0};
    shapes[0] = new sierra::Rectangle(rect_left_bottom, rect_right_top);

    const sierra::point_t bubble_center = {6.0, 1.0};
    const double bubble_radius = 2.0;
    const sierra::point_t bubble_anchor = {7.0, 1.0};
    shapes[1] = new sierra::Bubble(bubble_center, bubble_radius, bubble_anchor);

    const sierra::point_t ring_center = {-3.0, 3.0};
    const double ring_outer = 2.0;
    const double ring_inner = 1.0;
    shapes[2] = new sierra::Ring(ring_center, ring_outer, ring_inner);
  }
  catch (const std::exception& e)
  {
    sierra::deleteShapes(shapes, count);
    std::cerr << "Error: " << e.what() << "\n";
    return 1;
  }

  std::cout << "Before scaling:\n";
  sierra::printShapes(std::cout, shapes, count);

  sierra::point_t point = {0.0, 0.0};
  double k = 0.0;
  std::cout << "Enter point x, y and scale coefficient:\n";
  if (!(std::cin >> point.x >> point.y >> k))
  {
    sierra::deleteShapes(shapes, count);
    std::cerr << "Error: wrong input\n";
    return 1;
  }
  if (k <= 0)
  {
    sierra::deleteShapes(shapes, count);
    std::cerr << "Error: scale coefficient must be positive\n";
    return 1;
  }

  sierra::scaleAll(shapes, count, point, k);
  std::cout << "After scaling:\n";
  sierra::printShapes(std::cout, shapes, count);
  sierra::deleteShapes(shapes, count);
  return 0;
}
