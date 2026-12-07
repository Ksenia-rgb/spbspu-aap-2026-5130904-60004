#include <iostream>
#include <stdexcept>
#include <rectangle.hpp>
#include <triangle.hpp>
#include <concave.hpp>

namespace maldonado {
  void scaleShapes(Shape *const *shapes, std::size_t count, const point_t &p, double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("invalid scale");
    }
    for (std::size_t i = 0; i < count; ++i) {
      const point_t center = shapes[i]->getFrameRect().pos;
      const double dx = (center.x - p.x) * (k - 1.0);
      const double dy = (center.y - p.y) * (k - 1.0);
      shapes[i]->move(dx, dy);
      shapes[i]->scale(k);
    }
  }

  rectangle_t getOverallFrame(const Shape *const *shapes, std::size_t count)
  {
    rectangle_t frame = shapes[0]->getFrameRect();
    double minX = frame.pos.x - (frame.width / 2.0);
    double maxX = frame.pos.x + (frame.width / 2.0);
    double minY = frame.pos.y - (frame.height / 2.0);
    double maxY = frame.pos.y + (frame.height / 2.0);

    for (std::size_t i = 1; i < count; ++i) {
      frame = shapes[i]->getFrameRect();
      const double left = frame.pos.x - (frame.width / 2.0);
      const double right = frame.pos.x + (frame.width / 2.0);
      const double bottom = frame.pos.y - (frame.height / 2.0);
      const double top = frame.pos.y + (frame.height / 2.0);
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

    const double width = maxX - minX;
    const double height = maxY - minY;
    return {width, height, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void printShapes(const Shape *const *shapes, std::size_t count, std::ostream &out)
  {
    double total = 0.0;
    for (std::size_t i = 0; i < count; ++i) {
      const double area = shapes[i]->getArea();
      total += area;
      const rectangle_t frame = shapes[i]->getFrameRect();
      out << area << '\n';
      out << frame.pos.x << ' ' << frame.pos.y << ' ' << frame.width << ' ' << frame.height << '\n';
    }
    out << total << '\n';
    const rectangle_t overall = getOverallFrame(shapes, count);
    out << overall.pos.x << ' ' << overall.pos.y << ' ' << overall.width << ' ' << overall.height << '\n';
  }
}

int main()
{
  using namespace maldonado;

  const std::size_t count = 4;
  Shape *shapes[count] = {};

  try {
    shapes[0] = new Rectangle(4.0, 2.0, {1.0, 1.0});
    shapes[1] = new Triangle({0.0, 0.0}, {4.0, 0.0}, {0.0, 3.0});
    shapes[2] = new Concave({0.0, 0.0}, {3.0, 0.0}, {1.0, 1.0}, {0.0, 3.0});
    shapes[3] = new Rectangle(2.0, 2.0, {-2.0, -1.0});

    printShapes(shapes, count, std::cout);

    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    if (!(std::cin >> x >> y >> k)) {
      std::cerr << "invalid input\n";
      for (std::size_t i = 0; i < count; ++i) {
        delete shapes[i];
      }
      return 1;
    }
    if (k <= 0.0) {
      std::cerr << "invalid scale\n";
      for (std::size_t i = 0; i < count; ++i) {
        delete shapes[i];
      }
      return 1;
    }

    scaleShapes(shapes, count, {x, y}, k);
    printShapes(shapes, count, std::cout);
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    for (std::size_t i = 0; i < count; ++i) {
      delete shapes[i];
    }
    return 1;
  }

  for (std::size_t i = 0; i < count; ++i) {
    delete shapes[i];
  }
  return 0;
}
