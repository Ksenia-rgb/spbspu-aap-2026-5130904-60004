#include <cstddef>
#include <exception>
#include <iostream>
#include <ostream>
#include <stdexcept>

#include "composite-shape.hpp"
#include "../common/base-types.hpp"
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/triangle.hpp"
#include "../common/concave.hpp"

namespace
{
  const double rectangle_width = 4.0;
  const double rectangle_height = 2.0;
  const double rectangle_x = 1.0;
  const double rectangle_y = 1.0;

  const double second_width = 2.0;
  const double second_height = 2.0;
  const double second_x = -2.0;
  const double second_y = -1.0;

  const double triangle_ax = 0.0;
  const double triangle_ay = 0.0;
  const double triangle_bx = 4.0;
  const double triangle_by = 0.0;
  const double triangle_cx = 0.0;
  const double triangle_cy = 3.0;

  const double concave_ax = 0.0;
  const double concave_ay = 0.0;
  const double concave_bx = 3.0;
  const double concave_by = 0.0;
  const double concave_cx = 1.0;
  const double concave_cy = 1.0;
  const double concave_dx = 0.0;
  const double concave_dy = 3.0;

  const double zero = 0.0;
  const double one = 1.0;
}

namespace maldonado
{
  void scaleShapes(CompositeShape &shapes, const point_t &point, const double coefficient)
  {
    if (coefficient <= zero)
    {
      throw std::invalid_argument("invalid scale");
    }
    for (std::size_t i = 0; i < shapes.size(); ++i)
    {
      Shape &shape = shapes.at(i);
      const point_t center = shape.getFrameRect().pos;
      shape.move((center.x - point.x) * (coefficient - one), (center.y - point.y) * (coefficient - one));
      shape.scale(coefficient);
    }
  }

  void printShapes(const CompositeShape &shapes, std::ostream &out)
  {
    double total = zero;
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
    const Rectangle rect(rectangle_width, rectangle_height, point_t{rectangle_x, rectangle_y});
    const Triangle triangle(
        point_t{triangle_ax, triangle_ay}, point_t{triangle_bx, triangle_by}, point_t{triangle_cx, triangle_cy});
    const Concave concave(point_t{concave_ax, concave_ay}, point_t{concave_bx, concave_by},
        point_t{concave_cx, concave_cy}, point_t{concave_dx, concave_dy});
    const Rectangle second_rect(second_width, second_height, point_t{second_x, second_y});

    shapes.append(rect);
    shapes.append(triangle);
    shapes.append(concave);
    shapes.append(second_rect);

    printShapes(shapes, std::cout);

    double x = zero;
    double y = zero;
    double coefficient = zero;
    if (!(std::cin >> x >> y >> coefficient))
    {
      std::cerr << "Error: invalid input\n";
      return 1;
    }
    if (coefficient <= zero)
    {
      std::cerr << "Error: invalid scale\n";
      return 1;
    }

    scaleShapes(shapes, point_t{x, y}, coefficient);
    printShapes(shapes, std::cout);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }

  return 0;
}
