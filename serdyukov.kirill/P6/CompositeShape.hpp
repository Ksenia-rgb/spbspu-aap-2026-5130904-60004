#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"
#include <cstddef>
#include <utility>

namespace serdyukov
{
  class CompositeShape: public Shape
  {
  private:
    Shape** shapes_;
    std::size_t size_;
    std::size_t capacity_;

    void insert(std::size_t index, const Shape& shape);
    void swap(CompositeShape& other) noexcept;
    bool containsAddress(const Shape* shape) const noexcept;

  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;

    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;

    ~CompositeShape() override;

    void preappend(const Shape& shape);
    CompositeShape preappend(const Shape& shape) const;
    void preappend(const Shape* shape);
    CompositeShape preappend(const Shape* shape) const;
    void preappend(const CompositeShape& other);
    CompositeShape preappend(const CompositeShape& other) const;
    void preappend(CompositeShape&& other);
    CompositeShape preappend(CompositeShape&& other) const;

    void append(const Shape& shape);
    CompositeShape append(const Shape& shape) const;
    void append(const Shape* shape);
    CompositeShape append(const Shape* shape) const;
    void append(const CompositeShape& other);
    CompositeShape append(const CompositeShape& other) const;
    void append(CompositeShape&& other);
    CompositeShape append(CompositeShape&& other) const;

    void add(std::size_t index, const Shape& shape);
    CompositeShape add(std::size_t index, const Shape& shape) const;
    void add(std::size_t index, const Shape* shape);
    CompositeShape add(std::size_t index, const Shape* shape) const;
    void add(std::size_t index, const CompositeShape& other);
    CompositeShape add(std::size_t index, const CompositeShape& other) const;
    void add(std::size_t index, CompositeShape&& other);
    CompositeShape add(std::size_t index, CompositeShape&& other) const;

    std::size_t merge();
    std::pair< CompositeShape, std::size_t > merge() const;
    std::size_t merge(const Shape& shape);
    std::pair< CompositeShape, std::size_t > merge(const Shape& shape) const;
    std::size_t merge(const CompositeShape& other);
    std::pair< CompositeShape, std::size_t > merge(const CompositeShape& other) const;
    std::size_t merge(CompositeShape&& other);
    std::pair< CompositeShape, std::size_t > merge(CompositeShape&& other) const;

    std::size_t premerge(const Shape& shape);
    std::pair< CompositeShape, std::size_t > premerge(const Shape& shape) const;
    std::size_t premerge(const CompositeShape& other);
    std::pair< CompositeShape, std::size_t > premerge(const CompositeShape& other) const;
    std::size_t premerge(CompositeShape&& other);
    std::pair< CompositeShape, std::size_t > premerge(CompositeShape&& other) const;

    std::size_t mergeAt(std::size_t index, const Shape& shape);
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t index, const Shape& shape) const;
    std::size_t mergeAt(std::size_t index, const CompositeShape& other);
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t index, const CompositeShape& other) const;
    std::size_t mergeAt(std::size_t index, CompositeShape&& other);
    std::pair< CompositeShape, std::size_t > mergeAt(std::size_t index, CompositeShape&& other) const;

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
