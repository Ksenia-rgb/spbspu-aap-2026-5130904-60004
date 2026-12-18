#include "composite-shape.hpp"
#include <limits>
#include <stdexcept>
#include <utility>

odaci::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

odaci::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(other.empty() ? nullptr : std::make_unique< ShapePtr[] >(other.size_)),
  size_(other.size_)
{
  for (std::size_t i = 0; i < size_; ++i)
  {
    shapes_[i] = other.shapes_[i]->clone();
  }
}

odaci::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(std::move(other.shapes_)),
  size_(std::exchange(other.size_, 0))
{}

odaci::CompositeShape& odaci::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    *this = std::move(copy);
  }
  return *this;
}

odaci::CompositeShape& odaci::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    shapes_ = std::move(other.shapes_);
    size_ = std::exchange(other.size_, 0);
  }
  return *this;
}

void odaci::CompositeShape::preappend(const CloneableShape& shape)
{
  add(0, shape);
}

void odaci::CompositeShape::append(const CloneableShape& shape)
{
  add(size_, shape);
}

void odaci::CompositeShape::add(std::size_t index, const CloneableShape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid insertion index");
  }
  if (size_ == std::numeric_limits< std::size_t >::max())
  {
    throw std::length_error("Too many shapes");
  }
  auto next = std::make_unique< ShapePtr[] >(size_ + 1);
  next[index] = shape.clone();
  for (std::size_t i = 0; i < index; ++i)
  {
    next[i] = std::move(shapes_[i]);
  }
  for (std::size_t i = index; i < size_; ++i)
  {
    next[i + 1] = std::move(shapes_[i]);
  }
  shapes_ = std::move(next);
  ++size_;
}

odaci::Shape& odaci::CompositeShape::first()
{
  return at(0);
}

const odaci::Shape& odaci::CompositeShape::first() const
{
  return at(0);
}

odaci::Shape& odaci::CompositeShape::last()
{
  return at(size_ == 0 ? 0 : size_ - 1);
}

const odaci::Shape& odaci::CompositeShape::last() const
{
  return at(size_ == 0 ? 0 : size_ - 1);
}

odaci::Shape& odaci::CompositeShape::at(std::size_t index)
{
  return const_cast< Shape& >(static_cast< const CompositeShape& >(*this).at(index));
}

const odaci::Shape& odaci::CompositeShape::at(std::size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

odaci::Shape& odaci::CompositeShape::get(std::size_t index) noexcept
{
  return *shapes_[index];
}

const odaci::Shape& odaci::CompositeShape::get(std::size_t index) const noexcept
{
  return *shapes_[index];
}

void odaci::CompositeShape::remove(std::size_t index)
{
  at(index);
  for (std::size_t i = index; i + 1 < size_; ++i)
  {
    shapes_[i] = std::move(shapes_[i + 1]);
  }
  shapes_[--size_].reset();
}

void odaci::CompositeShape::dropFirst()
{
  remove(0);
}

void odaci::CompositeShape::dropLast()
{
  remove(size_ == 0 ? 0 : size_ - 1);
}

void odaci::CompositeShape::clear() noexcept
{
  shapes_.reset();
  size_ = 0;
}

std::size_t odaci::CompositeShape::size() const noexcept
{
  return size_;
}

bool odaci::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}
