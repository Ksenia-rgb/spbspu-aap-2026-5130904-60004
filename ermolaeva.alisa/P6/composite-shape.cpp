#include "composite-shape.hpp"

#include <memory>
#include <stdexcept>
#include <utility>

#include "../common/shape-utils.hpp"

namespace ermolaeva {
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.size_ == 0) {
      return;
    }
    Shape **const arr = new Shape *[other.size_];
    size_t i = 0;
    try {
      for (; i < other.size_; ++i) {
        arr[i] = other.shapes_[i]->clone();
      }
    } catch (...) {
      for (size_t j = 0; j < i; ++j) {
        delete arr[j];
      }
      delete[] arr;
      throw;
    }
    shapes_ = arr;
    size_ = other.size_;
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    CompositeShape tmp(other);
    swap(tmp);
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    CompositeShape tmp(std::move(other));
    swap(tmp);
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(size_t index, const Shape &shape)
  {
    if (index > size_) {
      throw std::out_of_range("CompositeShape::add: index out of range");
    }
    std::unique_ptr< Shape > copy(shape.clone());
    Shape **const arr = new Shape *[size_ + 1];
    for (size_t i = 0; i < index; ++i) {
      arr[i] = shapes_[i];
    }
    arr[index] = copy.get();
    for (size_t i = index; i < size_; ++i) {
      arr[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = arr;
    ++size_;
    copy.release();
  }

  Shape &CompositeShape::first()
  {
    return *shapes_[0];
  }

  const Shape &CompositeShape::first() const
  {
    return *shapes_[0];
  }

  Shape &CompositeShape::last()
  {
    return *shapes_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::at(size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("CompositeShape::at: index out of range");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("CompositeShape::at: index out of range");
    }
    return *shapes_[index];
  }

  Shape &CompositeShape::get(size_t index)
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("CompositeShape::remove: index out of range");
    }
    Shape **const arr = (size_ > 1) ? new Shape *[size_ - 1] : nullptr;
    for (size_t i = 0; i < index; ++i) {
      arr[i] = shapes_[i];
    }
    for (size_t i = index + 1; i < size_; ++i) {
      arr[i - 1] = shapes_[i];
    }
    delete shapes_[index];
    delete[] shapes_;
    shapes_ = arr;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    if (empty()) {
      throw std::out_of_range("CompositeShape::dropFirst: empty shape");
    }
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty()) {
      throw std::out_of_range("CompositeShape::dropLast: empty shape");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear()
  {
    for (size_t i = 0; i < size_; ++i) {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  size_t CompositeShape::size() const
  {
    return size_;
  }

  bool CompositeShape::empty() const
  {
    return size_ == 0;
  }

  double CompositeShape::getArea() const
  {
    double sum = 0.0;
    for (size_t i = 0; i < size_; ++i) {
      sum += shapes_[i]->getArea();
    }
    return sum;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty()) {
      throw std::logic_error("CompositeShape::getFrameRect: empty shape");
    }
    rectangle_t frame = shapes_[0]->getFrameRect();
    for (size_t i = 1; i < size_; ++i) {
      frame = unionFrame(frame, shapes_[i]->getFrameRect());
    }
    return frame;
  }

  void CompositeShape::move(const point_t &p)
  {
    if (empty()) {
      return;
    }
    const point_t center = getFrameRect().pos;
    move(p.x - center.x, p.y - center.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (size_t i = 0; i < size_; ++i) {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("CompositeShape::scale: factor must be positive");
    }
    if (empty()) {
      return;
    }
    const point_t center = getFrameRect().pos;
    for (size_t i = 0; i < size_; ++i) {
      isoScale(*shapes_[i], center, k);
    }
  }

  Shape *CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }
}
