
#ifndef POLYMORPHIC_COMPOSITE_SHAPE_HPP
#define POLYMORPHIC_COMPOSITE_SHAPE_HPP

#include "CompositeShape.hpp"
#include "../common/shape.hpp"

#include <cstddef>
#include <utility>

namespace serdyukov
{
  class PolymorphicCompositeShape: public Shape
  {
  private:
    CompositeShape composite_;

  public:
    PolymorphicCompositeShape() = default;
    PolymorphicCompositeShape(const CompositeShape& composite);
    PolymorphicCompositeShape(CompositeShape&& composite) noexcept;

    PolymorphicCompositeShape(const PolymorphicCompositeShape& other) = default;
    PolymorphicCompositeShape(PolymorphicCompositeShape&& other) noexcept = default;

    PolymorphicCompositeShape& operator=(const PolymorphicCompositeShape& other) = default;

    PolymorphicCompositeShape& operator=(PolymorphicCompositeShape&& other) noexcept = default;

    ~PolymorphicCompositeShape() override = default;

    void preappend(const Shape& shape);
    PolymorphicCompositeShape preappend(const Shape& shape) const;
    void preappend(const Shape* shape);
    PolymorphicCompositeShape preappend(const Shape* shape) const;
    void preappend(const CompositeShape& other);
    PolymorphicCompositeShape preappend(const CompositeShape& other) const;
    void preappend(CompositeShape&& other);
    PolymorphicCompositeShape preappend(CompositeShape&& other) const;

    void append(const Shape& shape);
    PolymorphicCompositeShape append(const Shape& shape) const;
    void append(const Shape* shape);
    PolymorphicCompositeShape append(const Shape* shape) const;
    void append(const CompositeShape& other);
    PolymorphicCompositeShape append(const CompositeShape& other) const;
    void append(CompositeShape&& other);
    PolymorphicCompositeShape append(CompositeShape&& other) const;

    void add(std::size_t index, const Shape& shape);
    PolymorphicCompositeShape add(std::size_t index, const Shape& shape) const;
    void add(std::size_t index, const Shape* shape);
    PolymorphicCompositeShape add(std::size_t index, const Shape* shape) const;
    void add(std::size_t index, const CompositeShape& other);
    PolymorphicCompositeShape add(std::size_t index, const CompositeShape& other) const;
    void add(std::size_t index, CompositeShape&& other);
    PolymorphicCompositeShape add(std::size_t index, CompositeShape&& other) const;

    std::size_t merge();
    std::pair< PolymorphicCompositeShape, std::size_t > merge() const;
    std::size_t merge(const Shape& shape);
    std::pair< PolymorphicCompositeShape, std::size_t > merge(const Shape& shape) const;
    std::size_t merge(const CompositeShape& other);
    std::pair< PolymorphicCompositeShape, std::size_t > merge(const CompositeShape& other) const;
    std::size_t merge(CompositeShape&& other);
    std::pair< PolymorphicCompositeShape, std::size_t > merge(CompositeShape&& other) const;

    std::size_t premerge(const Shape& shape);
    std::pair< PolymorphicCompositeShape, std::size_t > premerge(const Shape& shape) const;
    std::size_t premerge(const CompositeShape& other);
    std::pair< PolymorphicCompositeShape, std::size_t > premerge(const CompositeShape& other) const;
    std::size_t premerge(CompositeShape&& other);
    std::pair< PolymorphicCompositeShape, std::size_t > premerge(CompositeShape&& other) const;

    std::size_t mergeAt(std::size_t index, const Shape& shape);
    std::pair< PolymorphicCompositeShape, std::size_t > mergeAt(std::size_t index, const Shape& shape) const;
    std::size_t mergeAt(std::size_t index, const CompositeShape& other);
    std::pair< PolymorphicCompositeShape, std::size_t > mergeAt(std::size_t index, const CompositeShape& other) const;
    std::size_t mergeAt(std::size_t index, CompositeShape&& other);
    std::pair< PolymorphicCompositeShape, std::size_t > mergeAt(std::size_t index, CompositeShape&& other) const;

    Shape& first();
    const Shape& first() const;

    Shape& last();
    const Shape& last() const;

    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;

    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::size_t size() const noexcept;
    bool empty() const noexcept;

    void reserve(std::size_t new_capacity);
    void shrink();
    std::size_t capacity() const noexcept;

    double getArea() const override;
    rectangle_t getFrameRect() const override;

    void move(const point_t& point) override;
    void move(double dx, double dy) override;

    void scale(double coefficient) override;

    Shape* clone() const override;
  };
}

#endif
