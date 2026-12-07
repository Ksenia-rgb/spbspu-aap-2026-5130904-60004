#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>

namespace maldonado {
  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
    if (other.size_ == 0) {
      return;
    }
    Shape **tmp = new Shape *[other.size_];
    std::size_t i = 0;
    try {
      for (; i < other.size_; ++i) {
        tmp[i] = other.shapes_[i]->clone();
      }
    } catch (...) {
      for (std::size_t j = 0; j < i; ++j) {
        delete tmp[j];
      }
      delete[] tmp;
      throw;
    }
    shapes_ = tmp;
    size_ = other.size_;
    capacity_ = other.size_;
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this != &other) {
      CompositeShape tmp(other);
      swap(tmp);
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other) {
      clear();
      shapes_ = other.shapes_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.shapes_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  void CompositeShape::reserve(std::size_t newCapacity)
  {
    if (newCapacity <= capacity_) {
      return;
    }
    Shape **tmp = new Shape *[newCapacity];
    for (std::size_t i = 0; i < size_; ++i) {
      tmp[i] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = tmp;
    capacity_ = newCapacity;
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i) {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
    capacity_ = 0;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  void CompositeShape::push_back(Shape *shape)
  {
    if (shape == nullptr) {
      throw std::invalid_argument("null shape");
    }
    if (size_ == capacity_) {
      const std::size_t newCapacity = (capacity_ == 0) ? 2 : (capacity_ * 2);
      reserve(newCapacity);
    }
    shapes_[size_] = shape;
    ++size_;
  }

  void CompositeShape::push_back(const Shape *shape)
  {
    if (shape == nullptr) {
      throw std::invalid_argument("null shape");
    }
    Shape *copy = shape->clone();
    try {
      push_back(copy);
    } catch (...) {
      delete copy;
      throw;
    }
  }

  void CompositeShape::pop_back()
  {
    if (size_ == 0) {
      throw std::out_of_range("empty composite");
    }
    delete shapes_[size_ - 1];
    shapes_[size_ - 1] = nullptr;
    --size_;
  }

  Shape *CompositeShape::at(std::size_t index)
  {
    if (index >= size_) {
      throw std::out_of_range("index out of range");
    }
    return shapes_[index];
  }

  const Shape *CompositeShape::at(std::size_t index) const
  {
    if (index >= size_) {
      throw std::out_of_range("index out of range");
    }
    return shapes_[index];
  }

  Shape *CompositeShape::operator[](std::size_t index)
  {
    return shapes_[index];
  }

  const Shape *CompositeShape::operator[](std::size_t index) const
  {
    return shapes_[index];
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  double CompositeShape::getArea() const
  {
    double total = 0.0;
    for (std::size_t i = 0; i < size_; ++i) {
      total += shapes_[i]->getArea();
    }
    return total;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (size_ == 0) {
      throw std::logic_error("empty composite");
    }
    rectangle_t frame = shapes_[0]->getFrameRect();
    double minX = frame.pos.x - (frame.width / 2.0);
    double maxX = frame.pos.x + (frame.width / 2.0);
    double minY = frame.pos.y - (frame.height / 2.0);
    double maxY = frame.pos.y + (frame.height / 2.0);

    for (std::size_t i = 1; i < size_; ++i) {
      frame = shapes_[i]->getFrameRect();
      const double left = frame.pos.x - (frame.width / 2.0);
      const double right = frame.pos.x + (frame.width / 2.0);
      const double bottom = frame.pos.y - (frame.height / 2.0);
      const double top = frame.pos.y + (frame.height / 2.0);
      minX = std::min(minX, left);
      maxX = std::max(maxX, right);
      minY = std::min(minY, bottom);
      maxY = std::max(maxY, top);
    }

    const double width = maxX - minX;
    const double height = maxY - minY;
    return {width, height, {(minX + maxX) / 2.0, (minY + maxY) / 2.0}};
  }

  void CompositeShape::move(const point_t &p)
  {
    const rectangle_t frame = getFrameRect();
    move(p.x - frame.pos.x, p.y - frame.pos.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i) {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("invalid scale");
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i) {
      const point_t p = shapes_[i]->getFrameRect().pos;
      shapes_[i]->move((p.x - center.x) * (k - 1.0), (p.y - center.y) * (k - 1.0));
      shapes_[i]->scale(k);
    }
  }
}
