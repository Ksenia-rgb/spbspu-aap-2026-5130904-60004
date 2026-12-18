#include "composite-shape.hpp"

#include <stdexcept>
#include <utility>

alekseev::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0)
{}

alekseev::CompositeShape::CompositeShape(const CompositeShape & other):
  shapes_(other.size_ > 0 ? new Shape * [other.size_] : nullptr),
  size_(other.size_)
{
  size_t created = 0;
  try {
    for (; created < size_; ++created) {
      shapes_[created] = other.shapes_[created]->clone();
    }
  } catch (...) {
    for (size_t i = 0; i < created; ++i) {
      delete shapes_[i];
    }
    delete[] shapes_;
    throw;
  }
}

alekseev::CompositeShape::CompositeShape(CompositeShape && other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
}

alekseev::CompositeShape::~CompositeShape()
{
  clear();
}

alekseev::CompositeShape & alekseev::CompositeShape::operator=(const CompositeShape & other)
{
  if (this != &other) {
    CompositeShape temp(other);
    swap(temp);
  }
  return *this;
}

alekseev::CompositeShape & alekseev::CompositeShape::operator=(CompositeShape && other) noexcept
{
  if (this != &other) {
    clear();
    swap(other);
  }
  return *this;
}

void alekseev::CompositeShape::append(const Shape * shape)
{
  add(size_, shape);
}

void alekseev::CompositeShape::preappend(const Shape * shape)
{
  add(0, shape);
}

void alekseev::CompositeShape::add(size_t index, const Shape * shape)
{
  if (shape == nullptr) {
    throw std::invalid_argument("Shape pointer cannot be null");
  }
  if (index > size_) {
    throw std::out_of_range("Index out of range");
  }
  Shape ** new_shapes = new Shape * [size_ + 1];
  Shape * cloned = nullptr;
  try {
    cloned = shape->clone();
  } catch (...) {
    delete[] new_shapes;
    throw;
  }

  for (size_t i = 0; i < index; ++i) {
    new_shapes[i] = shapes_[i];
  }
  new_shapes[index] = cloned;
  for (size_t i = index; i < size_; ++i) {
    new_shapes[i + 1] = shapes_[i];
  }

  delete[] shapes_;
  shapes_ = new_shapes;
  ++size_;
}

alekseev::Shape & alekseev::CompositeShape::first()
{
  return at(0);
}

const alekseev::Shape & alekseev::CompositeShape::first() const
{
  return at(0);
}

alekseev::Shape & alekseev::CompositeShape::last()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return at(size_ - 1);
}

const alekseev::Shape & alekseev::CompositeShape::last() const
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  return at(size_ - 1);
}

alekseev::Shape & alekseev::CompositeShape::at(size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

const alekseev::Shape & alekseev::CompositeShape::at(size_t index) const
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return *shapes_[index];
}

alekseev::Shape & alekseev::CompositeShape::get(size_t index) noexcept
{
  return *shapes_[index];
}

const alekseev::Shape & alekseev::CompositeShape::get(size_t index) const noexcept
{
  return *shapes_[index];
}

void alekseev::CompositeShape::remove(size_t index)
{
  if (index >= size_) {
    throw std::out_of_range("Index out of range");
  }
  if (size_ == 1) {
    clear();
    return;
  }
  Shape ** new_shapes = new Shape * [size_ - 1];
  for (size_t i = 0; i < index; ++i) {
    new_shapes[i] = shapes_[i];
  }
  delete shapes_[index];
  for (size_t i = index + 1; i < size_; ++i) {
    new_shapes[i - 1] = shapes_[i];
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  --size_;
}

void alekseev::CompositeShape::dropFirst()
{
  remove(0);
}

void alekseev::CompositeShape::dropLast()
{
  if (empty()) {
    throw std::out_of_range("CompositeShape is empty");
  }
  remove(size_ - 1);
}

void alekseev::CompositeShape::clear() noexcept
{
  for (size_t i = 0; i < size_; ++i) {
    delete shapes_[i];
  }
  delete[] shapes_;
  shapes_ = nullptr;
  size_ = 0;
}

size_t alekseev::CompositeShape::size() const noexcept
{
  return size_;
}

bool alekseev::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void alekseev::CompositeShape::swap(CompositeShape & other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}
