#include "shape-utils.hpp"

#include <algorithm>
#include <stdexcept>

namespace ermolaeva {
  rectangle_t unionFrame(const rectangle_t &a, const rectangle_t &b)
  {
    const double left = std::min(a.pos.x - a.width / 2.0, b.pos.x - b.width / 2.0);
    const double right = std::max(a.pos.x + a.width / 2.0, b.pos.x + b.width / 2.0);
    const double bottom = std::min(a.pos.y - a.height / 2.0, b.pos.y - b.height / 2.0);
    const double top = std::max(a.pos.y + a.height / 2.0, b.pos.y + b.height / 2.0);

    rectangle_t result;
    result.width = right - left;
    result.height = top - bottom;
    result.pos.x = (left + right) / 2.0;
    result.pos.y = (bottom + top) / 2.0;
    return result;
  }

  void isoScale(Shape &shape, const point_t &p, double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("scale factor must be positive");
    }
    const point_t center = shape.getFrameRect().pos;
    shape.move(p);
    shape.move((center.x - p.x) * k, (center.y - p.y) * k);
    shape.scale(k);
  }
}
