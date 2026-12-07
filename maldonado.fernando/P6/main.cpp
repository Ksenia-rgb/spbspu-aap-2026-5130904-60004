#include <iostream>
#include <stdexcept>
#include <rectangle.hpp>
#include <triangle.hpp>
#include <concave.hpp>
#include <composite-shape.hpp>

namespace maldonado {
  void scaleComposite(CompositeShape &shapes, const point_t &p, double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("invalid scale");
    }
    const rectangle_t frame = shapes.getFrameRect();
    const double dx = (frame.pos.x - p.x) * (k - 1.0);
    const double dy = (frame.pos.y - p.y) * (k - 1.0);
    shapes.move(dx, dy);
    shapes.scale(k);
  }

  void printComposite(const CompositeShape &shapes, std::ostream &out)
  {
    out << shapes.getArea() << '\n';
    const rectangle_t overall = shapes.getFrameRect();
    out << overall.pos.x << ' ' << overall.pos.y << ' ' << overall.width << ' ' << overall.height << '\n';
    for (std::size_t i = 0; i < shapes.size(); ++i) {
      const Shape *shape = shapes.at(i);
      const double area = shape->getArea();
      const rectangle_t frame = shape->getFrameRect();
      out << area << '\n';
      out << frame.pos.x << ' ' << frame.pos.y << ' ' << frame.width << ' ' << frame.height << '\n';
    }
  }
}

int main()
{
  using namespace maldonado;

  CompositeShape shapes;
  try {
    shapes.push_back(new Rectangle(4.0, 2.0, {1.0, 1.0}));
    shapes.push_back(new Triangle({0.0, 0.0}, {4.0, 0.0}, {0.0, 3.0}));
    shapes.push_back(new Concave({0.0, 0.0}, {3.0, 0.0}, {1.0, 1.0}, {0.0, 3.0}));
    shapes.push_back(new Rectangle(2.0, 2.0, {-2.0, -1.0}));

    printComposite(shapes, std::cout);

    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    if (!(std::cin >> x >> y >> k)) {
      std::cerr << "invalid input\n";
      return 1;
    }
    if (k <= 0.0) {
      std::cerr << "invalid scale\n";
      return 1;
    }

    scaleComposite(shapes, {x, y}, k);
    printComposite(shapes, std::cout);
  } catch (const std::exception &e) {
    std::cerr << e.what() << '\n';
    return 1;
  }

  return 0;
}
