#include "Complexquad.hpp"
#include "Concave.hpp"
#include "Rectangle.hpp"
#include "base-types.hpp"
#include "shape.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <stdexcept>

namespace serdyukov {
  void scaleShapes(Shape *shapes[], point_t centers[], std::size_t size, const point_t &point, double coefficient);
  void printFrameRect(const rectangle_t &rectangle);
  rectangle_t getTotalFrameRect(Shape *shapes[], std::size_t size);
  void printShapes(Shape *shapes[], const char *names[], std::size_t size);
}

int main()
{
  const double pi = std::acos(-1.0);
  serdyukov::Rectangle rectangle(4.0, 2.0, {2.0, 1.0});

  serdyukov::Concave concave({-2.0, 0.0}, 1.0, 1.0, 1.0, 0.0, 2.0 * pi / 3.0, 4.0 * pi / 3.0);

  serdyukov::Complexquad complexquad({3.0, 0.0}, 1.0, 1.0, 1.0, 1.0, 0.0, pi / 2.0);

  serdyukov::Shape *shapes[] = {&rectangle, &concave, &complexquad};

  const char *names[] = {"Rectangle", "Concave", "Complexquad"};

  serdyukov::point_t centers[] = {{2.0, 1.0}, {-2.0, 0.0}, {3.0, 0.0}};

  std::cout << std::fixed << std::setprecision(3);
  std::cout << "Before scaling" << '\n';
  const std::size_t size = sizeof(shapes) / sizeof(shapes[0]);
  serdyukov::printShapes(shapes, names, size);

  serdyukov::point_t scaling_point = {0, 0};
  double coefficient = 0.0;
  std::cout << "\n Enter scaling point x y : ";

  if (!(std::cin >> scaling_point.x >> scaling_point.y)) {
    std::cerr << "Invalid scaling point\n";
    return 1;
  }
  std::cout << "\n Enter coefficient\n";
  if ((!(std::cin >> coefficient)) || coefficient <= 0.0) {
    std::cerr << "Invalid coefficient\n";
    return 1;
  }

  try {
    scaleShapes(shapes, centers, size, scaling_point, coefficient);
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }
  std::cout << "\nAfter scaling:\n";
  serdyukov::printShapes(shapes, names, size);
  return 0;
}

void serdyukov::scaleShapes(
    Shape *shapes[], point_t centers[], std::size_t size, const point_t &point, double coefficient)
{
  for (std::size_t i = 0; i < size; ++i) {
    const double dx = (coefficient - 1.0) * (centers[i].x - point.x);

    const double dy = (coefficient - 1.0) * (centers[i].y - point.y);

    const point_t newCenter{centers[i].x + dx, centers[i].y + dy};

    shapes[i]->scale(coefficient);
    shapes[i]->move(dx, dy);

    centers[i] = newCenter;
  }
}
void serdyukov::printFrameRect(const rectangle_t &rectangle)
{
  std::cout << "  Width: " << rectangle.width << '\n';
  std::cout << "  Height: " << rectangle.height << '\n';
  std::cout << "  Center: (" << rectangle.pos.x << ", " << rectangle.pos.y << ")\n";
}
serdyukov::rectangle_t serdyukov::getTotalFrameRect(Shape *shapes[], std::size_t size)
{
  const rectangle_t first = shapes[0]->getFrameRect();

  double minX = first.pos.x - first.width / 2.0;
  double maxX = first.pos.x + first.width / 2.0;
  double minY = first.pos.y - first.height / 2.0;
  double maxY = first.pos.y + first.height / 2.0;

  for (std::size_t i = 1; i < size; ++i) {
    const rectangle_t frame = shapes[i]->getFrameRect();

    minX = std::min(minX, frame.pos.x - frame.width / 2.0);
    maxX = std::max(maxX, frame.pos.x + frame.width / 2.0);

    minY = std::min(minY, frame.pos.y - frame.height / 2.0);
    maxY = std::max(maxY, frame.pos.y + frame.height / 2.0);
  }

  const point_t center{(minX + maxX) / 2.0, (minY + maxY) / 2.0};

  return rectangle_t(maxX - minX, maxY - minY, center);
}

void serdyukov::printShapes(Shape *shapes[], const char *names[], std::size_t size)
{
  double totalArea = 0.0;

  for (std::size_t i = 0; i < size; ++i) {
    std::cout << '\n' << names[i] << '\n';

    const double area = shapes[i]->getArea();
    totalArea += area;

    std::cout << "Area: " << area << '\n';

    std::cout << "Frame rectangle:\n";
    printFrameRect(shapes[i]->getFrameRect());
  }

  std::cout << "\nTotal area: " << totalArea << '\n';

  std::cout << "\nOverall frame rectangle:\n";
  printFrameRect(getTotalFrameRect(shapes, size));
}
