#include <cstddef>
#include <exception>
#include <iostream>
#include <ostream>
#include <stdexcept>
#include "composite-shape.hpp"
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
}

namespace maldonado
{
  void scaleShapes(CompositeShape &shapes, const point_t &p, double k)
  {
    if (k <= kZero)
    {
      throw std::invalid_argument("invalid scale");
    }
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      Shape &shape = shapes.at(i);
      const point_t center = shape.getFrameRect().pos;
      shape.move((center.x - p.x) * (k - kOne), (center.y - p.y) * (k - kOne));
      shape.scale(k);
    }
  }

  void printShapes(const CompositeShape &shapes, std::ostream &out)
  {
    double total = kZero;
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const double area = shapes.at(i).getArea();
      total += area;
      out << area << '\n';
    }
    out << total << '\n';

    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      const rectangle_t frame = shapes.at(i).getFrameRect();
      out << frame.pos.x << ' ' << frame.pos.y << ' ' << frame.width << ' ' << frame.height << '\n';
    }

    const rectangle_t overall = shapes.getFrameRect();
    out << overall.pos.x << ' ' << overall.pos.y << ' ' << overall.width << ' ' << overall.height << '\n';
  }
}

int main()
{
  using namespace maldonado;

  CompositeShape shapes;

  try
  {
    const Rectangle rect(kRectWidth, kRectHeight, {kRectX, kRectY});
    const Triangle triangle({kTriangleAx, kTriangleAy}, {kTriangleBx, kTriangleBy}, {kTriangleCx, kTriangleCy});
    const Concave concave(
        {kConcaveAx, kConcaveAy}, {kConcaveBx, kConcaveBy}, {kConcaveCx, kConcaveCy}, {kConcaveDx, kConcaveDy});
    const Rectangle secondRect(kSecondWidth, kSecondHeight, {kSecondX, kSecondY});

    shapes.append(rect);
    shapes.append(triangle);
    shapes.append(concave);
    shapes.append(secondRect);

    printShapes(shapes, std::cout);

    double x = kZero;
    double y = kZero;
    double k = kZero;
    if (!(std::cin >> x >> y >> k))
    {
      std::cerr << "Error: invalid input\n";
      return 1;
    }
    if (k <= kZero)
    {
      std::cerr << "Error: invalid scale\n";
      return 1;
    }

    scaleShapes(shapes, {x, y}, k);
    printShapes(shapes, std::cout);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }

  return 0;
}
