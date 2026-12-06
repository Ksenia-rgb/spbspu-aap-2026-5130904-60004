#include "rectangle.hpp"
#include <stdexcept>

kayumov::Rectangle::Rectangle(double width, double height, const point_t &pos)
    : rect_{width, height, pos} {
  if (width <= 0.0 || height <= 0.0) {
    throw std::invalid_argument("Rectangle dimensions must be positive");
  }
}

kayumov::Rectangle::Rectangle(const point_t &bottom_left,
                              const point_t &top_right)
    : rect_{top_right.x - bottom_left.x,
            top_right.y - bottom_left.y,
            {0.0, 0.0}} {
  constexpr double HALF = 0.5;
  rect_.pos = {(bottom_left.x + top_right.x) * HALF,
               (bottom_left.y + top_right.y) * HALF};
  if (rect_.width <= 0.0 || rect_.height <= 0.0) {
    throw std::invalid_argument("Invalid rectangle coordinates");
  }
}

double kayumov::Rectangle::getArea() const {
  return rect_.width * rect_.height;
}

kayumov::rectangle_t kayumov::Rectangle::getFrameRect() const { return rect_; }

void kayumov::Rectangle::move(const point_t &new_pos) { rect_.pos = new_pos; }

void kayumov::Rectangle::move(double dx, double dy) {
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void kayumov::Rectangle::scale(double factor) {
  if (factor <= 0.0) {
    throw std::invalid_argument("Scale factor must be positive");
  }
  rect_.width *= factor;
  rect_.height *= factor;
}
kayumov::Shape *kayumov::Rectangle::clone() const {
  return new Rectangle(*this);
}
