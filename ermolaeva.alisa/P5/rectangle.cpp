#include "rectangle.hpp"
#include <stdexcept>

ermolaeva::Rectangle::Rectangle(const point_t &pos, double width, double height)
    : pos_(pos), width_(width), height_(height) {
  if (width <= 0.0 || height <= 0.0) {
    throw std::invalid_argument("rectangle sides must be positive");
  }
}

ermolaeva::Rectangle::Rectangle(const point_t &leftBottom,
                                const point_t &rightTop)
    : pos_({(leftBottom.x + rightTop.x) / 2.0,
            (leftBottom.y + rightTop.y) / 2.0}),
      width_(rightTop.x - leftBottom.x), height_(rightTop.y - leftBottom.y) {
  if (width_ <= 0.0 || height_ <= 0.0) {
    throw std::invalid_argument("rectangle corners are incorrect");
  }
}

double ermolaeva::Rectangle::getArea() const { return width_ * height_; }

ermolaeva::rectangle_t ermolaeva::Rectangle::getFrameRect() const {
  return {width_, height_, pos_};
}

void ermolaeva::Rectangle::move(const point_t &p) { pos_ = p; }

void ermolaeva::Rectangle::move(double dx, double dy) {
  pos_.x += dx;
  pos_.y += dy;
}

void ermolaeva::Rectangle::scale(double k) {
  if (k <= 0.0) {
    throw std::invalid_argument("scale factor must be positive");
  }
  width_ *= k;
  height_ *= k;
}
