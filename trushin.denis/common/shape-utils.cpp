#include "shape-utils.hpp"
#include <ostream>
#include <stdexcept>
namespace trushin
{
  void scaleFigure(Shape& s, double k, point_t p)
  {
    const point_t f1 = s.getFrameRect().pos;
    s.move(p);
    const point_t f2 = s.getFrameRect().pos;
    s.scale(k);
    s.move(k * (f1.x - f2.x), k * (f1.y - f2.y));
  }

  rectangle_t generalRect(const Shape* const* s, size_t n)
  {
    if (n == 0)
    {
      throw std::invalid_argument("bad argument");
    }
    const rectangle_t first = s[0]->getFrameRect();
    double max_right = first.pos.x + first.width / 2;
    double max_left = first.pos.x - first.width / 2;
    double max_top = first.pos.y + first.height / 2;
    double max_bottom = first.pos.y - first.height / 2;
    for (size_t i = 1; i < n; ++i)
    {
      const rectangle_t r = s[i]->getFrameRect();
      if (r.pos.x + r.width / 2 > max_right)
      {
        max_right = r.pos.x + r.width / 2;
      }
      if (r.pos.x - r.width / 2 < max_left)
      {
        max_left = r.pos.x - r.width / 2;
      }
      if (r.pos.y + r.height / 2 > max_top)
      {
        max_top = r.pos.y + r.height / 2;
      }
      if (r.pos.y - r.height / 2 < max_bottom)
      {
        max_bottom = r.pos.y - r.height / 2;
      }
    }
    const double maxHeight = max_top - max_bottom;
    const double maxWidth = max_right - max_left;
    const point_t centr{(max_right + max_left) / 2, (max_bottom + max_top) / 2};
    return rectangle_t{maxWidth, maxHeight, centr};
  }

  void printFrame(std::ostream& out, const rectangle_t& r)
  {
    out << "(" << r.width << ", " << r.height << ", {" << r.pos.x << ", " << r.pos.y << "})";
  }
}
