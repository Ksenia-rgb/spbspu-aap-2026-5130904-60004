#include "figure-array.hpp"
#include <stdexcept>

namespace nozdracheva
{
  FigureArray::FigureArray():
    shapes_(nullptr),
    size_(0)
  {}

  FigureArray::FigureArray(const FigureArray& other):
    FigureArray()
  {
    std::unique_ptr< std::shared_ptr< Shape >[] > copy(new std::shared_ptr< Shape >[other.size_]);
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      std::size_t j = 0;
      while (j < i && other.shapes_[j].get() != other.shapes_[i].get())
      {
        ++j;
      }
      if (j < i)
      {
        copy[i] = copy[j];
      }
      else
      {
        copy[i].reset(other.shapes_[i]->clone());
      }
    }
    shapes_ = copy.release();
    size_ = other.size_;
  }

  FigureArray::FigureArray(FigureArray&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  FigureArray& FigureArray::operator=(const FigureArray& other)
  {
    if (this != &other)
    {
      FigureArray copy(other);
      swap(copy);
    }
    return *this;
  }

  FigureArray& FigureArray::operator=(FigureArray&& other) noexcept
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

  FigureArray::~FigureArray()
  {
    clear();
  }

  void FigureArray::swap(FigureArray& other) noexcept
  {
    std::swap(shapes_, other.shapes_);
    std::swap(size_, other.size_);
  }

  std::size_t FigureArray::size() const noexcept
  {
    return size_;
  }

  bool FigureArray::empty() const noexcept
  {
    return size_ == 0;
  }

  Shape& FigureArray::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid figure index");
    }
    return *shapes_[index];
  }

  const Shape& FigureArray::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid figure index");
    }
    return *shapes_[index];
  }

  Shape& FigureArray::get(std::size_t index)
  {
    return at(index);
  }

  const Shape& FigureArray::get(std::size_t index) const
  {
    return at(index);
  }

  Shape& FigureArray::first()
  {
    return at(0);
  }

  const Shape& FigureArray::first() const
  {
    return at(0);
  }

  Shape& FigureArray::last()
  {
    if (empty())
    {
      throw std::out_of_range("Empty figure array");
    }
    return at(size_ - 1);
  }

  const Shape& FigureArray::last() const
  {
    if (empty())
    {
      throw std::out_of_range("Empty figure array");
    }
    return at(size_ - 1);
  }

  void FigureArray::insertOne(std::size_t index, const std::shared_ptr< Shape >& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    if (!shape)
    {
      throw std::invalid_argument("Null shape");
    }
    std::unique_ptr< std::shared_ptr< Shape >[] > next(new std::shared_ptr< Shape >[size_ + 1]);
    for (std::size_t i = 0; i < index; ++i)
    {
      next[i] = shapes_[i];
    }
    next[index] = shape;
    for (std::size_t i = index; i < size_; ++i)
    {
      next[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = next.release();
    ++size_;
  }

  void FigureArray::insertMove(std::size_t index, FigureArray&& other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    if (this == &other || other.empty())
    {
      return;
    }
    std::unique_ptr< std::shared_ptr< Shape >[] > next(new std::shared_ptr< Shape >[size_ + other.size_]);
    for (std::size_t i = 0; i < index; ++i)
    {
      next[i] = std::move(shapes_[i]);
    }
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      next[index + i] = std::move(other.shapes_[i]);
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      next[other.size_ + i] = std::move(shapes_[i]);
    }
    size_ += other.size_;
    delete[] shapes_;
    shapes_ = next.release();
    other.clear();
  }

  void FigureArray::add(std::size_t index, const Shape& shape)
  {
    insertOne(index, std::shared_ptr< Shape >(shape.clone()));
  }

  void FigureArray::add(std::size_t index, const std::shared_ptr< Shape >& shape)
  {
    insertOne(index, shape);
  }

  void FigureArray::add(std::size_t index, const FigureArray& other)
  {
    FigureArray copy(other);
    insertMove(index, std::move(copy));
  }

  void FigureArray::add(std::size_t index, FigureArray&& other)
  {
    insertMove(index, std::move(other));
  }

  FigureArray FigureArray::add(std::size_t index, const FigureArray& other) const
  {
    FigureArray copy(*this);
    copy.add(index, other);
    return copy;
  }

  FigureArray FigureArray::add(std::size_t index, FigureArray&& other) const
  {
    FigureArray copy(*this);
    copy.add(index, std::move(other));
    return copy;
  }

  void FigureArray::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void FigureArray::append(const std::shared_ptr< Shape >& shape)
  {
    add(size_, shape);
  }

  void FigureArray::append(const FigureArray& other)
  {
    add(size_, other);
  }

  void FigureArray::append(FigureArray&& other)
  {
    add(size_, std::move(other));
  }

  FigureArray FigureArray::append(const FigureArray& other) const
  {
    return add(size_, other);
  }

  FigureArray FigureArray::append(FigureArray&& other) const
  {
    return add(size_, std::move(other));
  }

  void FigureArray::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void FigureArray::preappend(const std::shared_ptr< Shape >& shape)
  {
    add(0, shape);
  }

  void FigureArray::preappend(const FigureArray& other)
  {
    add(0, other);
  }

  void FigureArray::preappend(FigureArray&& other)
  {
    add(0, std::move(other));
  }

  FigureArray FigureArray::preappend(const FigureArray& other) const
  {
    return add(0, other);
  }

  FigureArray FigureArray::preappend(FigureArray&& other) const
  {
    return add(0, std::move(other));
  }

  void FigureArray::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid removal index");
    }
    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = std::move(shapes_[i + 1]);
    }
    shapes_[size_ - 1].reset();
    --size_;
    if (empty())
    {
      clear();
    }
  }

  void FigureArray::dropFirst()
  {
    remove(0);
  }

  void FigureArray::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("Empty figure array");
    }
    remove(size_ - 1);
  }

  void FigureArray::clear() noexcept
  {
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  std::shared_ptr< Shape > FigureArray::share(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Invalid figure index");
    }
    return shapes_[index];
  }

  bool FigureArray::contains(const Shape* shape) const noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (shapes_[i].get() == shape)
      {
        return true;
      }
    }
    return false;
  }

  std::size_t FigureArray::mergeAtImpl(std::size_t index, FigureArray&& other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    if (this == &other)
    {
      return merge();
    }
    FigureArray unique;
    std::size_t removed = 0;
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      if (contains(other.shapes_[i].get()) || unique.contains(other.shapes_[i].get()))
      {
        ++removed;
      }
      else
      {
        unique.append(other.shapes_[i]);
      }
    }
    insertMove(index, std::move(unique));
    other.clear();
    return removed;
  }

  std::size_t FigureArray::merge()
  {
    std::size_t removed = 0;
    std::size_t i = 0;
    while (i < size_)
    {
      bool duplicate = false;
      for (std::size_t j = 0; j < i; ++j)
      {
        if (shapes_[j].get() == shapes_[i].get())
        {
          duplicate = true;
          break;
        }
      }
      if (duplicate)
      {
        remove(i);
        ++removed;
      }
      else
      {
        ++i;
      }
    }
    return removed;
  }

  std::pair< FigureArray, std::size_t > FigureArray::merge() const
  {
    FigureArray copy(*this);
    const std::size_t removed = copy.merge();
    return {std::move(copy), removed};
  }

  std::size_t FigureArray::mergeAt(std::size_t index)
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    return merge();
  }

  std::pair< FigureArray, std::size_t > FigureArray::mergeAt(std::size_t index) const
  {
    if (index > size_)
    {
      throw std::out_of_range("Invalid insertion index");
    }
    return merge();
  }

  std::size_t FigureArray::mergeAt(std::size_t index, const Shape& shape)
  {
    FigureArray incoming;
    incoming.append(shape);
    return mergeAtImpl(index, std::move(incoming));
  }

  std::size_t FigureArray::mergeAt(std::size_t index, const std::shared_ptr< Shape >& shape)
  {
    FigureArray incoming;
    incoming.append(shape);
    return mergeAtImpl(index, std::move(incoming));
  }

  std::size_t FigureArray::mergeAt(std::size_t index, const FigureArray& other)
  {
    FigureArray incoming(other);
    return mergeAtImpl(index, std::move(incoming));
  }

  std::size_t FigureArray::mergeAt(std::size_t index, FigureArray&& other)
  {
    return mergeAtImpl(index, std::move(other));
  }

  std::pair< FigureArray, std::size_t > FigureArray::mergeAt(std::size_t index, const FigureArray& other) const
  {
    FigureArray copy(*this);
    const std::size_t removed = copy.mergeAt(index, other);
    return {std::move(copy), removed};
  }

  std::pair< FigureArray, std::size_t > FigureArray::mergeAt(std::size_t index, FigureArray&& other) const
  {
    FigureArray copy(*this);
    const std::size_t removed = copy.mergeAt(index, std::move(other));
    return {std::move(copy), removed};
  }

  std::size_t FigureArray::merge(const Shape& shape)
  {
    return mergeAt(size_, shape);
  }

  std::size_t FigureArray::merge(const std::shared_ptr< Shape >& shape)
  {
    return mergeAt(size_, shape);
  }

  std::size_t FigureArray::merge(const FigureArray& other)
  {
    return mergeAt(size_, other);
  }

  std::size_t FigureArray::merge(FigureArray&& other)
  {
    return mergeAt(size_, std::move(other));
  }

  std::pair< FigureArray, std::size_t > FigureArray::merge(const FigureArray& other) const
  {
    return mergeAt(size_, other);
  }

  std::pair< FigureArray, std::size_t > FigureArray::merge(FigureArray&& other) const
  {
    return mergeAt(size_, std::move(other));
  }

  std::size_t FigureArray::premerge()
  {
    return merge();
  }

  std::pair< FigureArray, std::size_t > FigureArray::premerge() const
  {
    return merge();
  }

  std::size_t FigureArray::premerge(const Shape& shape)
  {
    return mergeAt(0, shape);
  }

  std::size_t FigureArray::premerge(const std::shared_ptr< Shape >& shape)
  {
    return mergeAt(0, shape);
  }

  std::size_t FigureArray::premerge(const FigureArray& other)
  {
    return mergeAt(0, other);
  }

  std::size_t FigureArray::premerge(FigureArray&& other)
  {
    return mergeAt(0, std::move(other));
  }

  std::pair< FigureArray, std::size_t > FigureArray::premerge(const FigureArray& other) const
  {
    return mergeAt(0, other);
  }

  std::pair< FigureArray, std::size_t > FigureArray::premerge(FigureArray&& other) const
  {
    return mergeAt(0, std::move(other));
  }
}
