#include <cstddef>
#include <exception>
#include <iostream>
#include <ostream>
#include <stdexcept>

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
  const double half = 0.5;
}

namespace maldonado
{
  void scaleShapes(Shape **shapes, std::size_t count, const point_t &point, double coefficient)
  {
    if (coefficient <= zero)
    {
      throw std::invalid_argument("invalid scale");
    }
    for (std::size_t i = 0; i < count; ++i)
    {
      const point_t center = shapes[i]->getFrameRect().pos;
      const double dx = (center.x - point.x) * (coefficient - one);
      const double dy = (center.y - point.y) * (coefficient - one);
      shapes[i]->move(dx, dy);
      shapes[i]->scale(coefficient);
    }
  }

  rectangle_t getOverallFrame(Shape **shapes, std::size_t count)
  {
    rectangle_t frame = shapes[0]->getFrameRect();
    double left = frame.pos.x - (frame.width * half);
    double right = frame.pos.x + (frame.width * half);
    double bottom = frame.pos.y - (frame.height * half);
    double top = frame.pos.y + (frame.height * half);

    for (std::size_t i = 1; i < count; ++i)
    {
      frame = shapes[i]->getFrameRect();
      const double frame_left = frame.pos.x - (frame.width * half);
      const double frame_right = frame.pos.x + (frame.width * half);
      const double frame_bottom = frame.pos.y - (frame.height * half);
      const double frame_top = frame.pos.y + (frame.height * half);
      if (frame_left < left)
      {
        left = frame_left;
      }
      if (frame_right > right)
      {
        right = frame_right;
      }
      if (frame_bottom < bottom)
      {
        bottom = frame_bottom;
      }
      if (frame_top > top)
      {
        top = frame_top;
      }
    }

    const double width = right - left;
    const double height = top - bottom;
    return {width, height, {(left + right) * half, (bottom + top) * half}};
  }

  void printShapes(Shape **shapes, std::size_t count, std::ostream &out)
  {
    double total = zero;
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

  const std::size_t index_first = 0;
  const std::size_t index_second = 1;
  const std::size_t index_third = index_second + 1;
  const std::size_t index_fourth = index_third + 1;
  const std::size_t shape_count = index_fourth + 1;
  Shape *shapes[shape_count] = {};

  try
  {
    shapes[index_first] = new Rectangle(rectangle_width, rectangle_height, point_t{rectangle_x, rectangle_y});
    shapes[index_second] = new Triangle(
        point_t{triangle_ax, triangle_ay}, point_t{triangle_bx, triangle_by}, point_t{triangle_cx, triangle_cy});
    shapes[index_third] = new Concave(point_t{concave_ax, concave_ay}, point_t{concave_bx, concave_by},
        point_t{concave_cx, concave_cy}, point_t{concave_dx, concave_dy});
    shapes[index_fourth] = new Rectangle(second_width, second_height, point_t{second_x, second_y});

    printShapes(shapes, shape_count, std::cout);

    double x = zero;
    double y = zero;
    double coefficient = zero;
    if (!(std::cin >> x >> y >> coefficient))
    {
      std::cerr << "Error: invalid input\n";
      for (std::size_t i = 0; i < shape_count; ++i)
      {
        delete shapes[i];
      }
      return 1;
    }
    if (coefficient <= zero)
    {
      std::cerr << "Error: invalid scale\n";
      for (std::size_t i = 0; i < shape_count; ++i)
      {
        delete shapes[i];
      }
      return 1;
    }

    scaleShapes(shapes, shape_count, point_t{x, y}, coefficient);
    printShapes(shapes, shape_count, std::cout);
  }
  catch (const std::exception &e)
  {
    std::cerr << e.what() << '\n';
    for (std::size_t i = 0; i < shape_count; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  for (std::size_t i = 0; i < shape_count; ++i)
  {
    delete shapes[i];
  }
  return 0;
}
