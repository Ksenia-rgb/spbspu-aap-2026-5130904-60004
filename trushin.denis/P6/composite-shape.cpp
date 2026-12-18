#include "composite-shape.hpp"
#include <stdexcept>
#include <utility>
#include "../common/shape-utils.hpp"
namespace trushin
{
  CompositeShape::CompositeShape() noexcept:
    size_(0),
    shapes_(nullptr)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    size_(other.size_),
    shapes_(other.size_ == 0 ? nullptr : new Shape*[other.size_]{})
  {
    size_t count = 0;
    try
    {
      for (size_t i = 0; i < size_; ++i)
      {
        shapes_[i] = other.shapes_[i]->clone();
        ++count;
      }
    }
    catch (...)
    {
      for (size_t i = 0; i < count; ++i)
      {
        delete shapes_[i];
      }
      delete[] shapes_;
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    size_(other.size_),
    shapes_(other.shapes_)
  {
    other.size_ = 0;
    other.shapes_ = nullptr;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape copy(other);
      swap(copy);
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      swap(other);
    }
    return *this;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    std::swap(size_, other.size_);
    std::swap(shapes_, other.shapes_);
  }

  void CompositeShape::insertCopies(size_t index, const Shape* const* src, size_t n)
  {
    if (index > size_)
    {
      throw std::out_of_range("bad index");
    }
    if (n == 0)
    {
      return;
    }
    Shape** const fresh = new Shape*[size_ + n]();
    size_t count = 0;
    try
    {
      for (; count < n; ++count)
      {
        fresh[index + count] = src[count]->clone();
      }
    }
    catch (...)
    {
      for (size_t i = 0; i < count; ++i)
      {
        delete fresh[index + i];
      }
      delete[] fresh;
      throw;
    }
    for (size_t i = 0; i < index; ++i)
    {
      fresh[i] = shapes_[i];
    }
    for (size_t i = index; i < size_; ++i)
    {
      fresh[i + n] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = fresh;
    size_ += n;
  }

  void CompositeShape::insertOwned(size_t index, CompositeShape& other)
  {
    if (index > size_)
    {
      throw std::out_of_range("bad index");
    }
    if (&other == this)
    {
      CompositeShape copy(other);
      insertOwned(index, copy);
      return;
    }
    if (other.size_ == 0)
    {
      return;
    }
    Shape** const fresh = new Shape*[size_ + other.size_];
    for (size_t i = 0; i < index; ++i)
    {
      fresh[i] = shapes_[i];
    }
    for (size_t i = 0; i < other.size_; ++i)
    {
      fresh[index + i] = other.shapes_[i];
    }
    for (size_t i = index; i < size_; ++i)
    {
      fresh[i + other.size_] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = fresh;
    size_ += other.size_;
    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  void CompositeShape::add(size_t index, const Shape& shape)
  {
    const Shape* const src = &shape;
    insertCopies(index, &src, 1);
  }

  void CompositeShape::add(size_t index, const CompositeShape& other)
  {
    if (&other == this)
    {
      CompositeShape copy(other);
      insertOwned(index, copy);
    }
    else
    {
      insertCopies(index, other.shapes_, other.size_);
    }
  }

  void CompositeShape::add(size_t index, CompositeShape&& other)
  {
    insertOwned(index, other);
  }

  CompositeShape CompositeShape::add(size_t index, const Shape& shape) const
  {
    CompositeShape result(*this);
    result.add(index, shape);
    return result;
  }

  CompositeShape CompositeShape::add(size_t index, const CompositeShape& other) const
  {
    CompositeShape result(*this);
    result.add(index, other);
    return result;
  }

  CompositeShape CompositeShape::add(size_t index, CompositeShape&& other) const
  {
    CompositeShape result(*this);
    result.add(index, std::move(other));
    return result;
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::append(const CompositeShape& other)
  {
    add(size_, other);
  }

  void CompositeShape::append(CompositeShape&& other)
  {
    add(size_, std::move(other));
  }

  CompositeShape CompositeShape::append(const Shape& shape) const
  {
    return add(size_, shape);
  }

  CompositeShape CompositeShape::append(const CompositeShape& other) const
  {
    return add(size_, other);
  }

  CompositeShape CompositeShape::append(CompositeShape&& other) const
  {
    return add(size_, std::move(other));
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::preappend(const CompositeShape& other)
  {
    add(0, other);
  }

  void CompositeShape::preappend(CompositeShape&& other)
  {
    add(0, std::move(other));
  }

  CompositeShape CompositeShape::preappend(const Shape& shape) const
  {
    return add(0, shape);
  }

  CompositeShape CompositeShape::preappend(const CompositeShape& other) const
  {
    return add(0, other);
  }

  CompositeShape CompositeShape::preappend(CompositeShape&& other) const
  {
    return add(0, std::move(other));
  }

  bool CompositeShape::isDuplicate(const Shape* const* src, size_t i) const noexcept
  {
    for (size_t j = 0; j < size_; ++j)
    {
      if (shapes_[j] == src[i])
      {
        return true;
      }
    }
    for (size_t j = 0; j < i; ++j)
    {
      if (src[j] == src[i])
      {
        return true;
      }
    }
    return false;
  }

  size_t CompositeShape::countDuplicates(const Shape* const* src, size_t n) const noexcept
  {
    size_t count = 0;
    for (size_t i = 0; i < n; ++i)
    {
      if (isDuplicate(src, i))
      {
        ++count;
      }
    }
    return count;
  }

  size_t CompositeShape::mergeCopies(size_t index, const Shape* const* src, size_t n)
  {
    if (index > size_)
    {
      throw std::out_of_range("bad index");
    }
    const size_t duplicates = countDuplicates(src, n);
    if (duplicates == 0)
    {
      insertCopies(index, src, n);
      return 0;
    }
    const Shape** const unique = new const Shape*[n - duplicates + 1];
    size_t m = 0;
    for (size_t i = 0; i < n; ++i)
    {
      if (!isDuplicate(src, i))
      {
        unique[m] = src[i];
        ++m;
      }
    }
    try
    {
      insertCopies(index, unique, m);
    }
    catch (...)
    {
      delete[] unique;
      throw;
    }
    delete[] unique;
    return duplicates;
  }

  size_t CompositeShape::mergeAt(size_t index, const Shape& shape)
  {
    const Shape* const src = &shape;
    return mergeCopies(index, &src, 1);
  }

  size_t CompositeShape::mergeAt(size_t index, const CompositeShape& other)
  {
    return mergeCopies(index, other.shapes_, other.size_);
  }

  size_t CompositeShape::mergeAt(size_t index, CompositeShape&& other)
  {
    if (&other == this)
    {
      return mergeAt(index, static_cast< const CompositeShape& >(other));
    }
    const size_t duplicates = countDuplicates(other.shapes_, other.size_);
    if (duplicates != 0)
    {
      return mergeCopies(index, other.shapes_, other.size_);
    }
    insertOwned(index, other);
    return 0;
  }

  size_t CompositeShape::mergeAt(size_t index, const Shape& shape) const
  {
    if (index > size_)
    {
      throw std::out_of_range("bad index");
    }
    const Shape* const src = &shape;
    return countDuplicates(&src, 1);
  }

  size_t CompositeShape::mergeAt(size_t index, const CompositeShape& other) const
  {
    if (index > size_)
    {
      throw std::out_of_range("bad index");
    }
    return countDuplicates(other.shapes_, other.size_);
  }

  size_t CompositeShape::mergeAt(size_t index, CompositeShape&& other) const
  {
    return mergeAt(index, static_cast< const CompositeShape& >(other));
  }

  size_t CompositeShape::mergeAt()
  {
    size_t m = 0;
    size_t removed = 0;
    for (size_t i = 0; i < size_; ++i)
    {
      bool found = false;
      for (size_t j = 0; j < m && !found; ++j)
      {
        found = shapes_[j] == shapes_[i];
      }
      if (found)
      {
        ++removed;
      }
      else
      {
        shapes_[m] = shapes_[i];
        ++m;
      }
    }
    size_ = m;
    return removed;
  }

  size_t CompositeShape::mergeAt() const
  {
    size_t removed = 0;
    for (size_t i = 0; i < size_; ++i)
    {
      bool found = false;
      for (size_t j = 0; j < i && !found; ++j)
      {
        found = shapes_[j] == shapes_[i];
      }
      if (found)
      {
        ++removed;
      }
    }
    return removed;
  }

  size_t CompositeShape::merge(const Shape& shape)
  {
    return mergeAt(size_, shape);
  }

  size_t CompositeShape::merge(const CompositeShape& other)
  {
    return mergeAt(size_, other);
  }

  size_t CompositeShape::merge(CompositeShape&& other)
  {
    return mergeAt(size_, std::move(other));
  }

  size_t CompositeShape::merge(const Shape& shape) const
  {
    return mergeAt(size_, shape);
  }

  size_t CompositeShape::merge(const CompositeShape& other) const
  {
    return mergeAt(size_, other);
  }

  size_t CompositeShape::merge(CompositeShape&& other) const
  {
    return mergeAt(size_, std::move(other));
  }

  size_t CompositeShape::merge()
  {
    return mergeAt();
  }

  size_t CompositeShape::merge() const
  {
    return mergeAt();
  }

  size_t CompositeShape::premerge(const Shape& shape)
  {
    return mergeAt(0, shape);
  }

  size_t CompositeShape::premerge(const CompositeShape& other)
  {
    return mergeAt(0, other);
  }

  size_t CompositeShape::premerge(CompositeShape&& other)
  {
    return mergeAt(0, std::move(other));
  }

  size_t CompositeShape::premerge(const Shape& shape) const
  {
    return mergeAt(0, shape);
  }

  size_t CompositeShape::premerge(const CompositeShape& other) const
  {
    return mergeAt(0, other);
  }

  size_t CompositeShape::premerge(CompositeShape&& other) const
  {
    return mergeAt(0, std::move(other));
  }

  size_t CompositeShape::premerge()
  {
    return mergeAt();
  }

  size_t CompositeShape::premerge() const
  {
    return mergeAt();
  }

  Shape& CompositeShape::first()
  {
    return at(0);
  }

  const Shape& CompositeShape::first() const
  {
    return at(0);
  }

  Shape& CompositeShape::last()
  {
    return at(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    return at(size_ - 1);
  }

  Shape& CompositeShape::at(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("bad index");
    }
    return *shapes_[index];
  }

  const Shape& CompositeShape::at(size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("bad index");
    }
    return *shapes_[index];
  }

  Shape& CompositeShape::get(size_t index) noexcept
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(size_t index) const noexcept
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("bad index");
    }
    Shape** fresh = nullptr;
    if (size_ > 1)
    {
      fresh = new Shape*[size_ - 1];
      for (size_t i = 0; i < index; ++i)
      {
        fresh[i] = shapes_[i];
      }
      for (size_t i = index + 1; i < size_; ++i)
      {
        fresh[i - 1] = shapes_[i];
      }
    }
    delete shapes_[index];
    delete[] shapes_;
    shapes_ = fresh;
    --size_;
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  double CompositeShape::getArea() const
  {
    double sum = 0;
    for (size_t i = 0; i < size_; ++i)
    {
      sum += shapes_[i]->getArea();
    }
    return sum;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    return generalRect(shapes_, size_);
  }

  void CompositeShape::scale(double k, point_t p)
  {
    for (size_t i = 0; i < size_; ++i)
    {
      scaleFigure(*shapes_[i], k, p);
    }
  }

  void CompositeShape::move(point_t p)
  {
    const point_t center = getFrameRect().pos;
    move(p.x - center.x, p.y - center.y);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }
}
