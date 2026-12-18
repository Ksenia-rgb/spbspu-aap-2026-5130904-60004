#include <cstddef>
#include <iostream>
#include "../common/bubble.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
namespace trushin
{
  void output(const Shape* const* a, size_t n)
  {
    double sum = 0;
    for (size_t i = 0; i < n; ++i)
    {
      const double area = a[i]->getArea();
      sum += area;
      std::cout << "area = " << area << " Frame = ";
      printFrame(std::cout, a[i]->getFrameRect());
      std::cout << '\n';
    }
    std::cout << "summ = " << sum << '\n';
    std::cout << "general frame";
    printFrame(std::cout, generalRect(a, n));
    std::cout << '\n';
  }
}

int main()
{
  const double rectWidth = 4.0;
  const double rectHeight = 2.0;
  const double circleRadius = 3.0;
  const double circleX = -2.0;
  const double circleY = 5.0;
  const double bubbleRadius = 2.0;
  trushin::Shape* shapes[3] = {};
  try
  {
    shapes[0] = new trushin::Rectangle(rectWidth, rectHeight, {1.0, 1.0});
    shapes[1] = new trushin::Circle(circleRadius, {circleX, circleY});
    shapes[2] = new trushin::Bubble(bubbleRadius, {1.0, 0.0}, {0.0, 0.0});
    std::cout << "before" << '\n';
    trushin::output(shapes, 3);
    double x = 0;
    double y = 0;
    double k = 0;
    std::cin >> x >> y >> k;
    if (std::cin.fail() || k <= 0)
    {
      std::cerr << "bad input" << '\n';
      for (size_t i = 0; i < 3; ++i)
      {
        delete shapes[i];
      }
      return 1;
    }
    const trushin::point_t j{x, y};
    for (size_t i = 0; i < 3; ++i)
    {
      trushin::scaleFigure(*shapes[i], k, j);
    }
    std::cout << "after" << '\n';
    trushin::output(shapes, 3);
    for (size_t i = 0; i < 3; ++i)
    {
      delete shapes[i];
    }
  }
  catch (...)
  {
    for (size_t i = 0; i < 3; ++i)
    {
      delete shapes[i];
    }
    std::cerr << "error" << '\n';
    return 1;
  }
}
