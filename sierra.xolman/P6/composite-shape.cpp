#include "composite-shape.hpp"
#include <stdexcept>

sierra::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

sierra::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0)
  {
    return;
  }
  Shape** const copy = new Shape*[other.size_];
  size_t i = 0;
  try
  {
    for (; i < other.size_; ++i)
    {
      copy[i] = other.shapes_[i]->clone();
    }
  }
  catch (...)
  {
    for (size_t j = 0; j < i; ++j)
    {
      delete copy[j];
    }
    delete[] copy;
    throw;
  }
  shapes_ = copy;
  size_ = other.size_;
}

sierra::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

sierra::CompositeShape& sierra::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

sierra::CompositeShape& sierra::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    clear();
    swap(other);
  }
  return *this;
}

sierra::CompositeShape::~CompositeShape()
{
  clear();
}

void sierra::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void sierra::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void sierra::CompositeShape::add(size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("CompositeShape: wrong index");
  }
  Shape** const bigger = new Shape*[size_ + 1];
  Shape* copy = nullptr;
  try
  {
    copy = shape.clone();
  }
  catch (...)
  {
    delete[] bigger;
    throw;
  }
  for (size_t i = 0; i < index; ++i)
  {
    bigger[i] = shapes_[i];
  }
  bigger[index] = copy;
  for (size_t i = index; i < size_; ++i)
  {
    bigger[i + 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = bigger;
  ++size_;
}

sierra::Shape& sierra::CompositeShape::first()
{
  return at(0);
}

const sierra::Shape& sierra::CompositeShape::first() const
{
  return at(0);
}

sierra::Shape& sierra::CompositeShape::last()
{
  return at(size_ - 1);
}

const sierra::Shape& sierra::CompositeShape::last() const
{
  return at(size_ - 1);
}

sierra::Shape& sierra::CompositeShape::at(size_t index)
{
  const CompositeShape& self = *this;
  return const_cast< Shape& >(self.at(index));
}

const sierra::Shape& sierra::CompositeShape::at(size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape: wrong index");
  }
  return *shapes_[index];
}

sierra::Shape& sierra::CompositeShape::get(size_t index) noexcept
{
  return *shapes_[index];
}

const sierra::Shape& sierra::CompositeShape::get(size_t index) const noexcept
{
  return *shapes_[index];
}

void sierra::CompositeShape::remove(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("CompositeShape: wrong index");
  }
  delete shapes_[index];
  for (size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
  if (size_ == 0)
  {
    delete[] shapes_;
    shapes_ = nullptr;
  }
}

void sierra::CompositeShape::dropFirst()
{
  remove(0);
}

void sierra::CompositeShape::dropLast()
{
  remove(size_ - 1);
}

void sierra::CompositeShape::clear() noexcept
{
  for (size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

size_t sierra::CompositeShape::size() const noexcept
{
  return size_;
}

bool sierra::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void sierra::CompositeShape::swap(CompositeShape& other) noexcept
{
  Shape** const temp_shapes = shapes_;
  shapes_ = other.shapes_;
  other.shapes_ = temp_shapes;
  const size_t temp_size = size_;
  size_ = other.size_;
  other.size_ = temp_size;
}
