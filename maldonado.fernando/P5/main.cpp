#include <cstddef>
#include <exception>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include <base-types.hpp>
#include <shape.hpp>
#include <rectangle.hpp>
#include <triangle.hpp>
#include <concave.hpp>

namespace
{
  constexpr double kRectWidth = 4.0;
  constexpr double kRectHeight = 2.0;
  constexpr double kRectX = 1.0;
  constexpr double kRectY = 1.0;

  constexpr double kSecondWidth = 2.0;
  constexpr double kSecondHeight = 2.0;
  constexpr double kSecondX = -2.0;
  constexpr double kSecondY = -1.0;

  constexpr double kTriangleAx = 0.0;
  constexpr double kTriangleAy = 0.0;
  constexpr double kTriangleBx = 4.0;
  constexpr double kTriangleBy = 0.0;
  constexpr double kTriangleCx = 0.0;
  constexpr double kTriangleCy = 3.0;

  constexpr double kConcaveAx = 0.0;
  constexpr double kConcaveAy = 0.0;
  constexpr double kConcaveBx = 3.0;
  constexpr double kConcaveBy = 0.0;
  constexpr double kConcaveCx = 1.0;
  constexpr double kConcaveCy = 1.0;
  constexpr double kConcaveDx = 0.0;
  constexpr double kConcaveDy = 3.0;

  constexpr double kZero = 0.0;
  constexpr double kOne = 1.0;
  constexpr double kHalf = 0.5;

  constexpr std::size_t kShapeCount = 4;
}

namespace maldonado
{
  void scaleShapes(Shape *const *shapes, std::size_t count, const point_t &p, double k)
  {
    if (k <= kZero)
    {
      throw std::invalid_argument("invalid scale");
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      const point_t center = shapes[i]->getFrameRect().pos;
      const double dx = (center.x - p.x) * (k - kOne);
      const double dy = (center.y - p.y) * (k - kOne);
      shapes[i]->move(dx, dy);
      shapes[i]->scale(k);
    }
  }

  rectangle_t getOverallFrame(const Shape *const *shapes, std::size_t count)
  {
    rectangle_t frame = shapes[0]->getFrameRect();
    double minX = frame.pos.x - (frame.width * kHalf);
    double maxX = frame.pos.x + (frame.width * kHalf);
    double minY = frame.pos.y - (frame.height * kHalf);
    double maxY = frame.pos.y + (frame.height * kHalf);

    for (std::size_t i = 1; i < count; ++i)
    {
      frame = shapes[i]->getFrameRect();
      const double left = frame.pos.x - (frame.width * kHalf);
      const double right = frame.pos.x + (frame.width * kHalf);
      const double bottom = frame.pos.y - (frame.height * kHalf);
      const double top = frame.pos.y + (frame.height * kHalf);
      if (left < minX)
      {
        minX = left;
      }
      if (right > maxX)
      {
        maxX = right;
      }
      if (bottom < minY)
      {
        minY = bottom;
      }
      if (top > maxY)
      {
        maxY = top;
      }
    }

    const double width = maxX - minX;
    const double height = maxY - minY;
    return {width, height, {(minX + maxX) * kHalf, (minY + maxY) * kHalf}};
  }

  void printShapes(const Shape *const *shapes, std::size_t count, std::ostream &out)
  {
    double total = kZero;
    for (std::size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      total += area;
      out << area << '\n';
    }
    out << total << '\n';

    for (std::size_t i = 0; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      out << frame.pos.x << ' ' << frame.pos.y << ' ' << frame.width << ' ' << frame.height << '\n';
    }

    const rectangle_t overall = getOverallFrame(shapes, count);
    out << overall.pos.x << ' ' << overall.pos.y << ' ' << overall.width << ' ' << overall.height << '\n';
  }
}

int main()
{
  using namespace maldonado;

  Shape *shapes[kShapeCount] = {};

  try
  {
    std::size_t index = 0;
    shapes[index++] = new Rectangle(kRectWidth, kRectHeight, {kRectX, kRectY});
    shapes[index++] = new Triangle({kTriangleAx, kTriangleAy}, {kTriangleBx, kTriangleBy}, {kTriangleCx, kTriangleCy});
    shapes[index++] = new Concave(
        {kConcaveAx, kConcaveAy}, {kConcaveBx, kConcaveBy}, {kConcaveCx, kConcaveCy}, {kConcaveDx, kConcaveDy});
    shapes[index++] = new Rectangle(kSecondWidth, kSecondHeight, {kSecondX, kSecondY});

    printShapes(shapes, kShapeCount, std::cout);

    double x = kZero;
    double y = kZero;
    double k = kZero;
    if (!(std::cin >> x >> y >> k))
    {
      std::cerr << "Error: invalid input\n";
      for (std::size_t i = 0; i < kShapeCount; ++i)
      {
        delete shapes[i];
      }
      return 1;
    }
    if (k <= kZero)
    {
      std::cerr << "Error: invalid scale\n";
      for (std::size_t i = 0; i < kShapeCount; ++i)
      {
        delete shapes[i];
      }
      return 1;
    }

    scaleShapes(shapes, kShapeCount, {x, y}, k);
    printShapes(shapes, kShapeCount, std::cout);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
    for (std::size_t i = 0; i < kShapeCount; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  for (std::size_t i = 0; i < kShapeCount; ++i)
  {
    delete shapes[i];
  }
  return 0;
}
