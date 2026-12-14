
#include "PolymorphicCompositeShape.hpp"

#include <utility>

namespace serdyukov
{
  PolymorphicCompositeShape::PolymorphicCompositeShape(const CompositeShape& composite):
    composite_(composite)
  {}

  PolymorphicCompositeShape::PolymorphicCompositeShape(CompositeShape&& composite) noexcept:
    composite_(std::move(composite))
  {}

  void PolymorphicCompositeShape::preappend(const Shape& shape)
  {
    composite_.preappend(shape);
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::preappend(const Shape& shape) const
  {
    return PolymorphicCompositeShape(composite_.preappend(shape));
  }

  void PolymorphicCompositeShape::preappend(const Shape* shape)
  {
    composite_.preappend(shape);
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::preappend(const Shape* shape) const
  {
    return PolymorphicCompositeShape(composite_.preappend(shape));
  }

  void PolymorphicCompositeShape::preappend(const CompositeShape& other)
  {
    composite_.preappend(other);
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::preappend(const CompositeShape& other) const
  {
    return PolymorphicCompositeShape(composite_.preappend(other));
  }

  void PolymorphicCompositeShape::preappend(CompositeShape&& other)
  {
    composite_.preappend(std::move(other));
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::preappend(CompositeShape&& other) const
  {
    return PolymorphicCompositeShape(composite_.preappend(std::move(other)));
  }

  void PolymorphicCompositeShape::append(const Shape& shape)
  {
    composite_.append(shape);
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::append(const Shape& shape) const
  {
    return PolymorphicCompositeShape(composite_.append(shape));
  }

  void PolymorphicCompositeShape::append(const Shape* shape)
  {
    composite_.append(shape);
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::append(const Shape* shape) const
  {
    return PolymorphicCompositeShape(composite_.append(shape));
  }

  void PolymorphicCompositeShape::append(const CompositeShape& other)
  {
    composite_.append(other);
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::append(const CompositeShape& other) const
  {
    return PolymorphicCompositeShape(composite_.append(other));
  }

  void PolymorphicCompositeShape::append(CompositeShape&& other)
  {
    composite_.append(std::move(other));
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::append(CompositeShape&& other) const
  {
    return PolymorphicCompositeShape(composite_.append(std::move(other)));
  }

  void PolymorphicCompositeShape::add(std::size_t index, const Shape& shape)
  {
    composite_.add(index, shape);
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::add(std::size_t index, const Shape& shape) const
  {
    return PolymorphicCompositeShape(composite_.add(index, shape));
  }

  void PolymorphicCompositeShape::add(std::size_t index, const Shape* shape)
  {
    composite_.add(index, shape);
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::add(std::size_t index, const Shape* shape) const
  {
    return PolymorphicCompositeShape(composite_.add(index, shape));
  }

  void PolymorphicCompositeShape::add(std::size_t index, const CompositeShape& other)
  {
    composite_.add(index, other);
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::add(std::size_t index, const CompositeShape& other) const
  {
    return PolymorphicCompositeShape(composite_.add(index, other));
  }

  void PolymorphicCompositeShape::add(std::size_t index, CompositeShape&& other)
  {
    composite_.add(index, std::move(other));
  }

  PolymorphicCompositeShape PolymorphicCompositeShape::add(std::size_t index, CompositeShape&& other) const
  {
    return PolymorphicCompositeShape(composite_.add(index, std::move(other)));
  }

  std::size_t PolymorphicCompositeShape::merge()
  {
    return composite_.merge();
  }

  std::pair< PolymorphicCompositeShape, std::size_t > PolymorphicCompositeShape::merge() const
  {
    auto result = composite_.merge();

    return std::make_pair(PolymorphicCompositeShape(std::move(result.first)), result.second);
  }

  std::size_t PolymorphicCompositeShape::merge(const Shape& shape)
  {
    return composite_.merge(shape);
  }

  std::pair< PolymorphicCompositeShape, std::size_t > PolymorphicCompositeShape::merge(const Shape& shape) const
  {
    auto result = composite_.merge(shape);

    return std::make_pair(PolymorphicCompositeShape(std::move(result.first)), result.second);
  }

  std::size_t PolymorphicCompositeShape::merge(const CompositeShape& other)
  {
    return composite_.merge(other);
  }

  std::pair< PolymorphicCompositeShape, std::size_t > PolymorphicCompositeShape::merge(
      const CompositeShape& other) const
  {
    auto result = composite_.merge(other);

    return std::make_pair(PolymorphicCompositeShape(std::move(result.first)), result.second);
  }

  std::size_t PolymorphicCompositeShape::merge(CompositeShape&& other)
  {
    return composite_.merge(std::move(other));
  }

  std::pair< PolymorphicCompositeShape, std::size_t > PolymorphicCompositeShape::merge(CompositeShape&& other) const
  {
    auto result = composite_.merge(std::move(other));

    return std::make_pair(PolymorphicCompositeShape(std::move(result.first)), result.second);
  }

  std::size_t PolymorphicCompositeShape::premerge(const Shape& shape)
  {
    return composite_.premerge(shape);
  }

  std::pair< PolymorphicCompositeShape, std::size_t > PolymorphicCompositeShape::premerge(const Shape& shape) const
  {
    auto result = composite_.premerge(shape);

    return std::make_pair(PolymorphicCompositeShape(std::move(result.first)), result.second);
  }

  std::size_t PolymorphicCompositeShape::premerge(const CompositeShape& other)
  {
    return composite_.premerge(other);
  }

  std::pair< PolymorphicCompositeShape, std::size_t > PolymorphicCompositeShape::premerge(
      const CompositeShape& other) const
  {
    auto result = composite_.premerge(other);

    return std::make_pair(PolymorphicCompositeShape(std::move(result.first)), result.second);
  }

  std::size_t PolymorphicCompositeShape::premerge(CompositeShape&& other)
  {
    return composite_.premerge(std::move(other));
  }

  std::pair< PolymorphicCompositeShape, std::size_t > PolymorphicCompositeShape::premerge(CompositeShape&& other) const
  {
    auto result = composite_.premerge(std::move(other));

    return std::make_pair(PolymorphicCompositeShape(std::move(result.first)), result.second);
  }

  std::size_t PolymorphicCompositeShape::mergeAt(std::size_t index, const Shape& shape)
  {
    return composite_.mergeAt(index, shape);
  }

  std::pair< PolymorphicCompositeShape, std::size_t > PolymorphicCompositeShape::mergeAt(
      std::size_t index, const Shape& shape) const
  {
    auto result = composite_.mergeAt(index, shape);

    return std::make_pair(PolymorphicCompositeShape(std::move(result.first)), result.second);
  }

  std::size_t PolymorphicCompositeShape::mergeAt(std::size_t index, const CompositeShape& other)
  {
    return composite_.mergeAt(index, other);
  }

  std::pair< PolymorphicCompositeShape, std::size_t > PolymorphicCompositeShape::mergeAt(
      std::size_t index, const CompositeShape& other) const
  {
    auto result = composite_.mergeAt(index, other);

    return std::make_pair(PolymorphicCompositeShape(std::move(result.first)), result.second);
  }

  std::size_t PolymorphicCompositeShape::mergeAt(std::size_t index, CompositeShape&& other)
  {
    return composite_.mergeAt(index, std::move(other));
  }

  std::pair< PolymorphicCompositeShape, std::size_t > PolymorphicCompositeShape::mergeAt(
      std::size_t index, CompositeShape&& other) const
  {
    auto result = composite_.mergeAt(index, std::move(other));

    return std::make_pair(PolymorphicCompositeShape(std::move(result.first)), result.second);
  }

  Shape& PolymorphicCompositeShape::first()
  {
    return composite_.first();
  }

  const Shape& PolymorphicCompositeShape::first() const
  {
    return composite_.first();
  }

  Shape& PolymorphicCompositeShape::last()
  {
    return composite_.last();
  }

  const Shape& PolymorphicCompositeShape::last() const
  {
    return composite_.last();
  }

  Shape& PolymorphicCompositeShape::at(std::size_t index)
  {
    return composite_.at(index);
  }

  const Shape& PolymorphicCompositeShape::at(std::size_t index) const
  {
    return composite_.at(index);
  }

  Shape& PolymorphicCompositeShape::get(std::size_t index)
  {
    return composite_.get(index);
  }

  const Shape& PolymorphicCompositeShape::get(std::size_t index) const
  {
    return composite_.get(index);
  }

  void PolymorphicCompositeShape::remove(std::size_t index)
  {
    composite_.remove(index);
  }

  void PolymorphicCompositeShape::dropFirst()
  {
    composite_.dropFirst();
  }

  void PolymorphicCompositeShape::dropLast()
  {
    composite_.dropLast();
  }

  void PolymorphicCompositeShape::clear() noexcept
  {
    composite_.clear();
  }

  std::size_t PolymorphicCompositeShape::size() const noexcept
  {
    return composite_.size();
  }

  bool PolymorphicCompositeShape::empty() const noexcept
  {
    return composite_.empty();
  }

  void PolymorphicCompositeShape::reserve(std::size_t new_capacity)
  {
    composite_.reserve(new_capacity);
  }

  void PolymorphicCompositeShape::shrink()
  {
    composite_.shrink();
  }

  std::size_t PolymorphicCompositeShape::capacity() const noexcept
  {
    return composite_.capacity();
  }

  double PolymorphicCompositeShape::getArea() const
  {
    return composite_.getArea();
  }

  rectangle_t PolymorphicCompositeShape::getFrameRect() const
  {
    return composite_.getFrameRect();
  }

  void PolymorphicCompositeShape::move(const point_t& point)
  {
    composite_.move(point);
  }

  void PolymorphicCompositeShape::move(double dx, double dy)
  {
    composite_.move(dx, dy);
  }

  void PolymorphicCompositeShape::scale(double coefficient)
  {
    composite_.scale(coefficient);
  }

  Shape* PolymorphicCompositeShape::clone() const
  {
    return new PolymorphicCompositeShape(*this);
  }
}
