#include "composite-shape.hpp"
#include <stdexcept>

ryabchikov::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

ryabchikov::CompositeShape::CompositeShape(const CompositeShape &other):
  shapes_(nullptr),
  size_(0)
{
  if (other.size_ == 0)
  {
    return;
  }
  shapes_ = new Shape *[other.size_];
  try
  {
    for (size_t i = 0; i < other.size_; ++i)
    {
      shapes_[i] = other.shapes_[i]->clone();
      ++size_;
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

ryabchikov::CompositeShape::CompositeShape(CompositeShape &&other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

ryabchikov::CompositeShape::~CompositeShape()
{
  clear();
}

ryabchikov::CompositeShape &ryabchikov::CompositeShape::operator=(const CompositeShape &other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    clear();
    shapes_ = copy.shapes_;
    size_ = copy.size_;
    copy.shapes_ = nullptr;
    copy.size_ = 0;
  }
  return *this;
}

ryabchikov::CompositeShape &ryabchikov::CompositeShape::operator=(CompositeShape &&other) noexcept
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

void ryabchikov::CompositeShape::preappend(const Shape &shape)
{
  add(shape, 0);
}

void ryabchikov::CompositeShape::append(const Shape &shape)
{
  add(shape, size_);
}

void ryabchikov::CompositeShape::add(const Shape &shape, size_t index)
{
  if (index > size_)
  {
    throw std::out_of_range("composite shape: wrong index");
  }
  Shape *const copy = shape.clone();
  Shape **bigger = nullptr;
  try
  {
    bigger = new Shape *[size_ + 1];
  }
  catch (...)
  {
    delete copy;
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

ryabchikov::Shape &ryabchikov::CompositeShape::first()
{
  if (empty())
  {
    throw std::out_of_range("composite shape is empty");
  }
  return *shapes_[0];
}

const ryabchikov::Shape &ryabchikov::CompositeShape::first() const
{
  if (empty())
  {
    throw std::out_of_range("composite shape is empty");
  }
  return *shapes_[0];
}

ryabchikov::Shape &ryabchikov::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("composite shape is empty");
  }
  return *shapes_[size_ - 1];
}

const ryabchikov::Shape &ryabchikov::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("composite shape is empty");
  }
  return *shapes_[size_ - 1];
}

ryabchikov::Shape &ryabchikov::CompositeShape::at(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("composite shape: wrong index");
  }
  return *shapes_[index];
}

const ryabchikov::Shape &ryabchikov::CompositeShape::at(size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("composite shape: wrong index");
  }
  return *shapes_[index];
}

ryabchikov::Shape &ryabchikov::CompositeShape::get(size_t index)
{
  return *shapes_[index];
}

const ryabchikov::Shape &ryabchikov::CompositeShape::get(size_t index) const
{
  return *shapes_[index];
}

void ryabchikov::CompositeShape::remove(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("composite shape: wrong index");
  }
  delete shapes_[index];
  for (size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = shapes_[i + 1];
  }
  --size_;
  if (size_ == 0)
  {
    delete[] shapes_;
    shapes_ = nullptr;
  }
}

void ryabchikov::CompositeShape::dropFirst()
{
  if (empty())
  {
    throw std::out_of_range("composite shape is empty");
  }
  remove(0);
}

void ryabchikov::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("composite shape is empty");
  }
  remove(size_ - 1);
}

void ryabchikov::CompositeShape::clear()
{
  for (size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

size_t ryabchikov::CompositeShape::size() const
{
  return size_;
}

bool ryabchikov::CompositeShape::empty() const
{
  return size_ == 0;
}
