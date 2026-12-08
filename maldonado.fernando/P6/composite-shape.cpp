#include "composite-shape.hpp"
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <utility>
#include "../common/base-types.hpp"
#include "../common/shape.hpp"

namespace maldonado
{
  namespace
  {
    const double k_zero = 0.0;
    const double k_one = 1.0;
    const double k_half = 0.5;
  }

  CompositeShape::CompositeShape():
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape &other):
    shapes_(nullptr),
    size_(other.size_)
  {
    if (size_ == 0)
    {
      return;
    }
    shapes_ = new Shape *[size_];
    std::size_t i = 0;
    try
    {
      for (; i < size_; ++i)
      {
        shapes_[i] = other.shapes_[i]->clone();
      }
    }
    catch (...)
    {
      for (std::size_t j = 0; j < i; ++j)
      {
        delete shapes_[j];
      }
      delete[] shapes_;
      shapes_ = nullptr;
      size_ = 0;
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape &CompositeShape::operator=(const CompositeShape &other)
  {
    if (this != &other)
    {
      CompositeShape tmp(other);
      swap(tmp);
    }
    return *this;
  }

  CompositeShape &CompositeShape::operator=(CompositeShape &&other) noexcept
  {
    if (this != &other)
    {
      clear();
      shapes_ = other.shapes_;
      size_ = other.size_;
      other.shapes_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  void CompositeShape::preappend(const Shape &shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape &shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape &shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("index out of range");
    }
    Shape *const copy = shape.clone();
    Shape **tmp = nullptr;
    try
    {
      tmp = new Shape *[size_ + 1];
      for (std::size_t i = 0; i < index; ++i)
      {
        tmp[i] = shapes_[i];
      }
      tmp[index] = copy;
      for (std::size_t i = index; i < size_; ++i)
      {
        tmp[i + 1] = shapes_[i];
      }
    }
    catch (...)
    {
      delete copy;
      delete[] tmp;
      throw;
    }
    delete[] shapes_;
    shapes_ = tmp;
    ++size_;
  }

  Shape &CompositeShape::first()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("empty composite");
    }
    return *shapes_[0];
  }

  const Shape &CompositeShape::first() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("empty composite");
    }
    return *shapes_[0];
  }

  Shape &CompositeShape::last()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("empty composite");
    }
    return *shapes_[size_ - 1];
  }

  const Shape &CompositeShape::last() const
  {
    if (size_ == 0)
    {
      throw std::out_of_range("empty composite");
    }
    return *shapes_[size_ - 1];
  }

  Shape &CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("index out of range");
    }
    return *shapes_[index];
  }

  const Shape &CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("index out of range");
    }
    return *shapes_[index];
  }

  Shape &CompositeShape::get(std::size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape &CompositeShape::get(std::size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("index out of range");
    }
    Shape *const removed = shapes_[index];
    Shape **tmp = nullptr;
    if (size_ > 1)
    {
      tmp = new Shape *[size_ - 1];
      for (std::size_t i = 0; i < index; ++i)
      {
        tmp[i] = shapes_[i];
      }
      for (std::size_t i = index + 1; i < size_; ++i)
      {
        tmp[i - 1] = shapes_[i];
      }
    }
    delete removed;
    delete[] shapes_;
    shapes_ = tmp;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (size_ == 0)
    {
      throw std::out_of_range("empty composite");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  void CompositeShape::swap(CompositeShape &other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }

  double CompositeShape::getArea() const
  {
    double total = k_zero;
    for (std::size_t i = 0; i < size_; ++i)
    {
      total += shapes_[i]->getArea();
    }
    return total;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (size_ == 0)
    {
      throw std::logic_error("empty composite");
    }
    rectangle_t frame = shapes_[0]->getFrameRect();
    double min_x = frame.pos.x - (frame.width * k_half);
    double max_x = frame.pos.x + (frame.width * k_half);
    double min_y = frame.pos.y - (frame.height * k_half);
    double max_y = frame.pos.y + (frame.height * k_half);

    for (std::size_t i = 1; i < size_; ++i)
    {
      frame = shapes_[i]->getFrameRect();
      const double left = frame.pos.x - (frame.width * k_half);
      const double right = frame.pos.x + (frame.width * k_half);
      const double bottom = frame.pos.y - (frame.height * k_half);
      const double top = frame.pos.y + (frame.height * k_half);
      min_x = std::min(min_x, left);
      max_x = std::max(max_x, right);
      min_y = std::min(min_y, bottom);
      max_y = std::max(max_y, top);
    }

    const double width = max_x - min_x;
    const double height = max_y - min_y;
    return {width, height, {(min_x + max_x) * k_half, (min_y + max_y) * k_half}};
  }

  void CompositeShape::move(const point_t &p)
  {
    const rectangle_t frame = getFrameRect();
    move(p.x - frame.pos.x, p.y - frame.pos.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double k)
  {
    if (k <= k_zero)
    {
      throw std::invalid_argument("invalid scale");
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i)
    {
      const point_t pos = shapes_[i]->getFrameRect().pos;
      shapes_[i]->move((pos.x - center.x) * (k - k_one), (pos.y - center.y) * (k - k_one));
      shapes_[i]->scale(k);
    }
  }
}
