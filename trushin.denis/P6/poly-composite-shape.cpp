#include "poly-composite-shape.hpp"
#include <stdexcept>
namespace trushin
{
  double PolyCompositeShape::getArea() const
  {
    return CompositeShape::getArea();
  }

  rectangle_t PolyCompositeShape::getFrameRect() const
  {
    return CompositeShape::getFrameRect();
  }

  void PolyCompositeShape::move(point_t p)
  {
    CompositeShape::move(p);
  }

  void PolyCompositeShape::move(double dx, double dy)
  {
    CompositeShape::move(dx, dy);
  }

  void PolyCompositeShape::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("bad parametr");
    }
    CompositeShape::scale(k, getFrameRect().pos);
  }

  Shape* PolyCompositeShape::clone() const
  {
    return new PolyCompositeShape(*this);
  }
}
