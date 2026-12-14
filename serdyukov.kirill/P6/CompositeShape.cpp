#include "CompositeShape.hpp"
#include <stdexcept>
#include <limits>
#include <utility>
#include <algorithm>

namespace serdyukov
{
  constexpr double half = 0.5;

  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0),
    capacity_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }

    Shape** const new_shapes = new Shape* [other.capacity_]
    {
    };
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      new_shapes[i] = (*other.shapes_[i]).clone();
    }

    shapes_ = new_shapes;
    size_ = other.size_;
    capacity_ = other.capacity_;
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_),
    capacity_(other.capacity_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this == &other)
    {
      return *this;
    }
    CompositeShape copy(other);
    (*this).swap(copy);
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this == &other)
    {
      return *this;
    }
    clear();
    delete[] shapes_;

    shapes_ = other.shapes_;
    size_ = other.size_;
    capacity_ = other.capacity_;

    other.capacity_ = 0;
    other.size_ = 0;
    other.shapes_ = nullptr;

    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
    delete[] shapes_;
  }

  void CompositeShape::swap(CompositeShape& other) noexcept
  {
    Shape** const shapes = shapes_;
    shapes_ = other.shapes_;
    other.shapes_ = shapes;

    const std::size_t current_size = size_;
    size_ = other.size_;
    other.size_ = current_size;

    const std::size_t current_capacity = capacity_;
    capacity_ = other.capacity_;
    other.capacity_ = current_capacity;
  }

  void CompositeShape::insert(std::size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index of insertion is out of range");
    }
    if (size_ == std::numeric_limits< std::size_t >::max())
    {
      throw std::length_error("CompositeShape is too large");
    }
    if (size_ == capacity_)
    {
      const std::size_t new_capacity = capacity_ + 1;
      reserve(new_capacity);
    }

    Shape* const new_shape = shape.clone();

    for (std::size_t i = size_; i > index; --i)
    {
      shapes_[i] = shapes_[i - 1];
    }

    shapes_[index] = new_shape;
    ++size_;
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    insert(0, shape);
  }

  CompositeShape CompositeShape::preappend(const Shape& shape) const
  {
    CompositeShape result(*this);
    result.preappend(shape);
    return result;
  }

  void CompositeShape::preappend(const Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Cannot add nullptr");
    }
    preappend(*shape);
  }

  CompositeShape CompositeShape::preappend(const Shape* shape) const
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Cannot add nullptr");
    }

    CompositeShape copy(*this);
    copy.preappend(*shape);
    return copy;
  }

  void CompositeShape::preappend(const CompositeShape& other)
  {
    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::logic_error("Too large CompositeShape");
    }
    CompositeShape copy(other);
    preappend(std::move(copy));
    return;
  }

  CompositeShape CompositeShape::preappend(const CompositeShape& other) const
  {
    CompositeShape copy(*this);
    copy.preappend(other);
    return copy;
  }

  void CompositeShape::preappend(CompositeShape&& other)
  {
    if (this == &other)
    {
      return;
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    reserve(size_ + other.size_);

    for (std::size_t i = size_; i > 0; --i)
    {
      shapes_[i + other.size_ - 1] = shapes_[i - 1];
    }
    for (std::size_t i = 0; i < other.size_; ++i)
    {
      shapes_[i] = other.shapes_[i];
    }
    size_ += other.size_;

    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape CompositeShape::preappend(CompositeShape&& other) const
  {
    CompositeShape result(*this);
    result.preappend(std::move(other));
    return result;
  }

  void CompositeShape::append(const Shape& shape)
  {
    insert(size_, shape);
  }

  CompositeShape CompositeShape::append(const Shape& shape) const
  {
    CompositeShape result(*this);
    result.append(shape);
    return result;
  }

  void CompositeShape::append(const Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Cannot add a null shape");
    }

    append(*shape);
  }

  CompositeShape CompositeShape::append(const Shape* shape) const
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Cannot add a null shape");
    }
    CompositeShape result(*this);
    result.append(*shape);
    return result;
  }

  void CompositeShape::append(const CompositeShape& other)
  {
    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }
    const std::size_t size = other.size_;
    reserve(size_ + size);
    for (std::size_t i = 0; i < size; ++i)
    {
      append(*other.shapes_[i]);
    }
  }

  CompositeShape CompositeShape::append(const CompositeShape& other) const
  {
    CompositeShape result(*this);
    result.append(other);
    return result;
  }

  void CompositeShape::append(CompositeShape&& other)
  {
    if (this == &other)
    {
      return;
    }

    if (other.size_ > std::numeric_limits< std::size_t >::max() - size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    reserve(size_ + other.size_);

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      shapes_[size_ + i] = other.shapes_[i];
    }

    size_ += other.size_;
    other.size_ = 0;
    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.capacity_ = 0;
  }

  CompositeShape CompositeShape::append(CompositeShape&& other) const
  {
    CompositeShape result(*this);
    result.append(std::move(other));
    return result;
  }

  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    insert(index, shape);
  }

  CompositeShape CompositeShape::add(std::size_t index, const Shape& shape) const
  {
    CompositeShape copy(*this);
    copy.add(index, shape);
    return copy;
  }

  void CompositeShape::add(std::size_t index, const Shape* shape)
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Cannot add a null shape");
    }

    add(index, *shape);
  }

  CompositeShape CompositeShape::add(std::size_t index, const Shape* shape) const
  {
    if (shape == nullptr)
    {
      throw std::invalid_argument("Cannot add a null shape");
    }
    CompositeShape copy(*this);
    copy.add(index, *shape);
    return copy;
  }

  void CompositeShape::add(std::size_t index, const CompositeShape& other)
  {
    CompositeShape copy(other);
    add(index, std::move(copy));
  }

  CompositeShape CompositeShape::add(std::size_t index, const CompositeShape& other) const
  {
    CompositeShape result(*this);
    result.add(index, other);
    return result;
  }

  void CompositeShape::add(std::size_t index, CompositeShape&& other)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index is out of range");
    }
    if (this == &other)
    {
      return;
    }
    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }
    reserve(size_ + other.size_);

    for (std::size_t i = size_; i > index; --i)
    {
      shapes_[i + other.size_ - 1] = shapes_[i - 1];
    }

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      shapes_[i + index] = other.shapes_[i];
    }

    size_ += other.size_;
    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  CompositeShape CompositeShape::add(std::size_t index, CompositeShape&& other) const
  {
    CompositeShape result(*this);
    result.add(index, std::move(other));
    return result;
  }

  std::size_t CompositeShape::merge()
  {
    std::size_t duplicates = 0;
    std::size_t unique_size = 0;

    for (std::size_t i = 0; i < size_; ++i)
    {
      bool duplicate = false;

      for (std::size_t j = 0; j < unique_size; ++j)
      {
        if (shapes_[j] == shapes_[i])
        {
          duplicate = true;
          break;
        }
      }

      if (duplicate)
      {
        ++duplicates;
      }
      else
      {
        shapes_[unique_size] = shapes_[i];
        ++unique_size;
      }
    }

    for (std::size_t i = unique_size; i < size_; ++i)
    {
      shapes_[i] = nullptr;
    }

    size_ = unique_size;
    return duplicates;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge() const
  {
    CompositeShape result;
    result.reserve(size_);

    std::size_t duplicates = 0;

    for (std::size_t i = 0; i < size_; ++i)
    {
      bool duplicate = false;

      for (std::size_t j = 0; j < i; ++j)
      {
        if (shapes_[j] == shapes_[i])
        {
          duplicate = true;
          break;
        }
      }

      if (duplicate)
      {
        ++duplicates;
      }
      else
      {
        result.append(*shapes_[i]);
      }
    }

    return std::make_pair(std::move(result), duplicates);
  }

  std::size_t CompositeShape::merge(const Shape& shape)
  {
    if (containsAddress(&shape))
    {
      return 1;
    }

    append(shape);
    return 0;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge(const Shape& shape) const
  {
    CompositeShape result(*this);

    if (containsAddress(&shape))
    {
      return std::make_pair(std::move(result), std::size_t{1});
    }

    result.append(shape);

    return std::make_pair(std::move(result), std::size_t{0});
  }

  std::size_t CompositeShape::merge(const CompositeShape& other)
  {
    if (this == &other)
    {
      return size_;
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    reserve(size_ + other.size_);

    std::size_t duplicates = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      const Shape* const shape = other.shapes_[i];
      bool duplicate = containsAddress(shape);

      for (std::size_t j = 0; j < i && !duplicate; ++j)
      {
        if (other.shapes_[j] == shape)
        {
          duplicate = true;
        }
      }

      if (duplicate)
      {
        ++duplicates;
      }
      else
      {
        append(*shape);
      }
    }

    return duplicates;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge(const CompositeShape& other) const
  {
    CompositeShape result(*this);

    if (this == &other)
    {
      return std::make_pair(std::move(result), size_);
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    result.reserve(size_ + other.size_);

    std::size_t duplicates = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      bool duplicate = containsAddress(other.shapes_[i]);

      for (std::size_t j = 0; j < i && !duplicate; ++j)
      {
        if (other.shapes_[j] == other.shapes_[i])
        {
          duplicate = true;
        }
      }

      if (duplicate)
      {
        ++duplicates;
      }
      else
      {
        result.append(*other.shapes_[i]);
      }
    }

    return std::make_pair(std::move(result), duplicates);
  }

  std::size_t CompositeShape::merge(CompositeShape&& other)
  {
    if (this == &other)
    {
      return size_;
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    reserve(size_ + other.size_);

    std::size_t duplicates = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      if (containsAddress(other.shapes_[i]))
      {
        ++duplicates;
      }
      else
      {
        shapes_[size_] = other.shapes_[i];
        ++size_;
      }
    }

    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;

    return duplicates;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::merge(CompositeShape&& other) const
  {
    if (this == &other)
    {
      return std::make_pair(CompositeShape(*this), size_);
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    CompositeShape result(*this);
    result.reserve(size_ + other.size_);

    std::size_t duplicates = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      if (containsAddress(other.shapes_[i]) || result.containsAddress(other.shapes_[i]))
      {
        ++duplicates;
      }
      else
      {
        result.shapes_[result.size_] = other.shapes_[i];
        ++result.size_;
      }
    }

    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;

    return std::make_pair(std::move(result), duplicates);
  }

  std::size_t CompositeShape::premerge(const Shape& shape)
  {
    if (containsAddress(&shape))
    {
      return 1;
    }

    preappend(shape);
    return 0;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::premerge(const Shape& shape) const
  {
    CompositeShape result(*this);

    if (containsAddress(&shape))
    {
      return std::make_pair(std::move(result), std::size_t{1});
    }

    result.preappend(shape);

    return std::make_pair(std::move(result), std::size_t{0});
  }

  std::size_t CompositeShape::premerge(const CompositeShape& other)
  {
    if (this == &other)
    {
      return size_;
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    reserve(size_ + other.size_);

    std::size_t duplicates = 0;
    std::size_t inserted = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      const Shape* const shape = other.shapes_[i];
      bool duplicate = containsAddress(shape);

      for (std::size_t j = 0; j < i && !duplicate; ++j)
      {
        if (other.shapes_[j] == shape)
        {
          duplicate = true;
        }
      }

      if (duplicate)
      {
        ++duplicates;
      }
      else
      {
        add(inserted, *shape);
        ++inserted;
      }
    }

    return duplicates;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::premerge(const CompositeShape& other) const
  {
    CompositeShape result(*this);

    if (this == &other)
    {
      return std::make_pair(std::move(result), size_);
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    result.reserve(size_ + other.size_);

    std::size_t duplicates = 0;
    std::size_t inserted = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      const Shape* const shape = other.shapes_[i];
      bool duplicate = containsAddress(shape);

      for (std::size_t j = 0; j < i; ++j)
      {
        if (other.shapes_[j] == shape)
        {
          duplicate = true;
          break;
        }
      }

      if (duplicate)
      {
        ++duplicates;
      }
      else
      {
        result.add(inserted, *shape);
        ++inserted;
      }
    }

    return std::make_pair(std::move(result), duplicates);
  }

  std::size_t CompositeShape::premerge(CompositeShape&& other)
  {
    if (this == &other)
    {
      return size_;
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    reserve(size_ + other.size_);

    std::size_t duplicates = 0;
    std::size_t inserted = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      Shape* const shape = other.shapes_[i];

      if (containsAddress(shape))
      {
        ++duplicates;
      }
      else
      {
        for (std::size_t j = size_; j > inserted; --j)
        {
          shapes_[j] = shapes_[j - 1];
        }

        shapes_[inserted] = shape;
        ++size_;
        ++inserted;
      }
    }

    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;

    return duplicates;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::premerge(CompositeShape&& other) const
  {
    if (this == &other)
    {
      return std::make_pair(CompositeShape(*this), size_);
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    CompositeShape result(*this);
    result.reserve(size_ + other.size_);

    std::size_t duplicates = 0;
    std::size_t inserted = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      Shape* const shape = other.shapes_[i];

      if (containsAddress(shape) || result.containsAddress(shape))
      {
        ++duplicates;
      }
      else
      {
        for (std::size_t j = result.size_; j > inserted; --j)
        {
          result.shapes_[j] = result.shapes_[j - 1];
        }

        result.shapes_[inserted] = shape;
        ++result.size_;
        ++inserted;
      }
    }

    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;

    return std::make_pair(std::move(result), duplicates);
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, const Shape& shape)
  {
    if (containsAddress(&shape))
    {
      return 1;
    }

    add(index, shape);
    return 0;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::mergeAt(std::size_t index, const Shape& shape) const
  {
    CompositeShape result(*this);

    if (containsAddress(&shape))
    {
      return std::make_pair(std::move(result), std::size_t{1});
    }

    result.add(index, shape);

    return std::make_pair(std::move(result), std::size_t{0});
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, const CompositeShape& other)
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape index out of range");
    }

    if (this == &other)
    {
      return size_;
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    reserve(size_ + other.size_);

    std::size_t duplicates = 0;
    std::size_t inserted = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      const Shape* const shape = other.shapes_[i];
      bool duplicate = containsAddress(shape);

      for (std::size_t j = 0; j < i; ++j)
      {
        if (other.shapes_[j] == shape)
        {
          duplicate = true;
          break;
        }
      }

      if (duplicate)
      {
        ++duplicates;
      }
      else
      {
        add(index + inserted, *shape);
        ++inserted;
      }
    }

    return duplicates;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::mergeAt(std::size_t index, const CompositeShape& other) const
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape index out of range");
    }

    CompositeShape result(*this);

    if (this == &other)
    {
      return std::make_pair(std::move(result), size_);
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    result.reserve(size_ + other.size_);

    std::size_t duplicates = 0;
    std::size_t inserted = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      const Shape* const shape = other.shapes_[i];
      bool duplicate = containsAddress(shape);

      for (std::size_t j = 0; j < i && !duplicate; ++j)
      {
        if (other.shapes_[j] == shape)
        {
          duplicate = true;
        }
      }

      if (duplicate)
      {
        ++duplicates;
      }
      else
      {
        result.add(index + inserted, *shape);
        ++inserted;
      }
    }

    return std::make_pair(std::move(result), duplicates);
  }

  std::size_t CompositeShape::mergeAt(std::size_t index, CompositeShape&& other)
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape index out of range");
    }

    if (this == &other)
    {
      return size_;
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    reserve(size_ + other.size_);

    std::size_t duplicates = 0;
    std::size_t inserted = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      Shape* const shape = other.shapes_[i];

      if (containsAddress(shape))
      {
        ++duplicates;
      }
      else
      {
        for (std::size_t j = size_; j > index + inserted; --j)
        {
          shapes_[j] = shapes_[j - 1];
        }

        shapes_[index + inserted] = shape;
        ++size_;
        ++inserted;
      }
    }

    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;

    return duplicates;
  }

  std::pair< CompositeShape, std::size_t > CompositeShape::mergeAt(std::size_t index, CompositeShape&& other) const
  {
    if (index > size_)
    {
      throw std::out_of_range("CompositeShape index out of range");
    }

    if (this == &other)
    {
      return std::make_pair(CompositeShape(*this), size_);
    }

    if (size_ > std::numeric_limits< std::size_t >::max() - other.size_)
    {
      throw std::length_error("CompositeShape is too large");
    }

    CompositeShape result(*this);
    result.reserve(size_ + other.size_);

    std::size_t duplicates = 0;
    std::size_t inserted = 0;

    for (std::size_t i = 0; i < other.size_; ++i)
    {
      Shape* const shape = other.shapes_[i];

      if (containsAddress(shape) || result.containsAddress(shape))
      {
        ++duplicates;
      }
      else
      {
        for (std::size_t j = result.size_; j > index + inserted; --j)
        {
          result.shapes_[j] = result.shapes_[j - 1];
        }

        result.shapes_[index + inserted] = shape;
        ++result.size_;
        ++inserted;
      }
    }

    delete[] other.shapes_;
    other.shapes_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;

    return std::make_pair(std::move(result), duplicates);
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }
    return *shapes_[0];
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }

    return *shapes_[0];
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }

    return *shapes_[size_ - 1];
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("CompositeShape is empty");
    }

    return *shapes_[size_ - 1];
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (empty() || index >= size_)
    {
      throw std::out_of_range("CompositeShape index is out of range");
    }

    return *shapes_[index];
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (empty() || index >= size_)
    {
      throw std::out_of_range("CompositeShape index is out of range");
    }

    return *shapes_[index];
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return at(index);
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return at(index);
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("CompositeShape removal index is out of range");
    }

    delete shapes_[index];

    for (std::size_t i = index; i + 1 < size_; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }

    --size_;
    shapes_[size_] = nullptr;
  }

  void CompositeShape::dropFirst()
  {
    if (!empty())
    {
      remove(0);
    }
  }

  void CompositeShape::dropLast()
  {
    if (!empty())
    {
      remove(size_ - 1);
    }
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    if (size_ > 0)
    {
      return false;
    }
    return true;
  }

  void CompositeShape::reserve(std::size_t new_capacity)
  {
    if (new_capacity <= capacity_)
    {
      return;
    }

    Shape** const new_shapes = new Shape*[new_capacity];

    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }

    delete[] shapes_;

    shapes_ = new_shapes;
    capacity_ = new_capacity;
  }

  void CompositeShape::shrink()
  {
    if (size_ == capacity_)
    {
      return;
    }

    if (size_ == 0)
    {
      delete[] shapes_;
      shapes_ = nullptr;
      capacity_ = 0;
      return;
    }

    Shape** const new_shapes = new Shape*[size_];

    for (std::size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }

    delete[] shapes_;
    shapes_ = new_shapes;
    capacity_ = size_;
  }

  std::size_t CompositeShape::capacity() const noexcept
  {
    return capacity_;
  }

  double CompositeShape::getArea() const
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      total_area += (*shapes_[i]).getArea();
    }

    return total_area;
  }

  rectangle_t CompositeShape::getFrameRect() const
  {
    if (empty())
    {
      throw std::logic_error("Empty CompositeShape has no frame");
    }
    const rectangle_t first_frame = (*shapes_[0]).getFrameRect();

    double min_x = first_frame.pos.x - first_frame.width * half;
    double max_x = first_frame.pos.x + first_frame.width * half;
    double max_y = first_frame.pos.y + first_frame.height * half;
    double min_y = first_frame.pos.y - first_frame.height * half;

    for (std::size_t i = 1; i < size_; ++i)
    {
      const rectangle_t frame = (*shapes_[i]).getFrameRect();

      min_x = std::min(min_x, frame.pos.x - frame.width * half);
      max_x = std::max(max_x, frame.pos.x + frame.width * half);
      min_y = std::min(min_y, frame.pos.y - frame.height * half);
      max_y = std::max(max_y, frame.pos.y + frame.height * half);
    }
    const point_t frame_center{(min_x + max_x) * half, (min_y + max_y) * half};

    return rectangle_t(max_x - min_x, max_y - min_y, frame_center);
  }

  void CompositeShape::move(const point_t& point)
  {
    if (empty())
    {
      return;
    }
    const point_t center = getFrameRect().pos;

    const double dx = point.x - center.x;
    const double dy = point.y - center.y;

    move(dx, dy);
  }

  void CompositeShape::move(double dx, double dy)
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      (*shapes_[i]).move(dx, dy);
    }
  }
  void CompositeShape::scale(double coefficient)
  {
    if (coefficient <= 0.0)
    {
      throw std::invalid_argument("Invalid scale coefficient");
    }

    if (empty())
    {
      return;
    }

    const point_t composite_center = (*this).getFrameRect().pos;

    for (std::size_t i = 0; i < size_; ++i)
    {
      const point_t old_center = (*shapes_[i]).getFrameRect().pos;

      (*shapes_[i]).scale(coefficient);

      const point_t new_center{composite_center.x + (old_center.x - composite_center.x) * coefficient,
          composite_center.y + (old_center.y - composite_center.y) * coefficient};

      (*shapes_[i]).move(new_center);
    }
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }

    size_ = 0;
  }

  bool CompositeShape::containsAddress(const Shape* shape) const noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      if (shapes_[i] == shape)
      {
        return true;
      }
    }

    return false;
  }
}
