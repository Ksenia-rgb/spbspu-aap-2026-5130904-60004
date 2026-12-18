#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include <memory>
#include "../common/cloneable-shape.hpp"

namespace odaci
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    void preappend(const CloneableShape& shape);
    void append(const CloneableShape& shape);
    void add(std::size_t index, const CloneableShape& shape);
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index) noexcept;
    const Shape& get(std::size_t index) const noexcept;
    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    std::size_t size() const noexcept;
    bool empty() const noexcept;

  private:
    using ShapePtr = std::unique_ptr< CloneableShape >;
    std::unique_ptr< ShapePtr[] > shapes_;
    std::size_t size_;
  };
}

#endif
