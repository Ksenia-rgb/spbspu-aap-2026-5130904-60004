#include "diamond.hpp"
#include <stdexcept>

ermolaeva::Diamond::Diamond(const point_t &center, double horDiagonal,
                            double verDiagonal)
    : center_(center), horDiagonal_(horDiagonal), verDiagonal_(verDiagonal) {
  if (horDiagonal <= 0.0 || verDiagonal <= 0.0) {
    throw std::invalid_argument("diagonals must be positive");
  }
}

double ermolaeva::Diamond::getArea() const {
  return horDiagonal_ * verDiagonal_ / 2.0;
}

ermolaeva::rectangle_t ermolaeva::Diamond::getFrameRect() const {
  return {horDiagonal_, verDiagonal_, center_};
}

void ermolaeva::Diamond::move(const point_t &p) { center_ = p; }

void ermolaeva::Diamond::move(double dx, double dy) {
  center_.x += dx;
  center_.y += dy;
}

void ermolaeva::Diamond::scale(double k) {
  if (k <= 0.0) {
    throw std::invalid_argument("scale factor must be positive");
  }
  horDiagonal_ *= k;
  verDiagonal_ *= k;
}
