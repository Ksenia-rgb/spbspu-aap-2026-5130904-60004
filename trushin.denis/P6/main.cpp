#include <cstddef>
#include <exception>
#include <iostream>
#include "../common/bubble.hpp"
#include "../common/circle.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "composite-shape.hpp"
#include "poly-composite-shape.hpp"
namespace trushin
{
  void output(const CompositeShape& cs)
  {
    for (size_t i = 0; i < cs.size(); ++i)
    {
      const Shape& s = cs.at(i);
      std::cout << "area = " << s.getArea() << " Frame = ";
      printFrame(std::cout, s.getFrameRect());
      std::cout << '\n';
    }
    std::cout << "summ = " << cs.getArea() << '\n';
    std::cout << "general frame";
    printFrame(std::cout, cs.getFrameRect());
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
  const double smallSize = 1.0;
  const double innerY = 6.0;
  const double innerRectX = 6.0;
  const double innerCircleX = 8.0;
  const double smallBubbleX = 4.0;
  const double smallBubbleY = -4.0;
  const double bubbleShift = 0.5;
  try
  {
    trushin::PolyCompositeShape inner;
    inner.append(trushin::Rectangle(smallSize, smallSize, {innerRectX, innerY}));
    inner.append(trushin::Circle(smallSize, {innerCircleX, innerY}));
    trushin::PolyCompositeShape outer;
    outer.append(trushin::Bubble(smallSize, {smallBubbleX + bubbleShift, smallBubbleY}, {smallBubbleX, smallBubbleY}));
    outer.append(static_cast< const trushin::Shape& >(inner));
    trushin::CompositeShape shapes;
    shapes.append(trushin::Rectangle(rectWidth, rectHeight, {1.0, 1.0}));
    shapes.append(trushin::Circle(circleRadius, {circleX, circleY}));
    shapes.append(trushin::Bubble(bubbleRadius, {1.0, 0.0}, {0.0, 0.0}));
    shapes.append(static_cast< const trushin::Shape& >(outer));
    std::cout << "before" << '\n';
    trushin::output(shapes);
    double x = 0;
    double y = 0;
    double k = 0;
    std::cin >> x >> y >> k;
    if (std::cin.fail() || k <= 0)
    {
      std::cerr << "bad input" << '\n';
      return 1;
    }
    shapes.scale(k, {x, y});
    std::cout << "after" << '\n';
    trushin::output(shapes);
  }
  catch (const std::exception& e)
  {
    std::cerr << e.what() << '\n';
    return 1;
  }
}
