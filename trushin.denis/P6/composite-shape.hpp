#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP
#include <cstddef>
#include "../common/shape.hpp"
namespace trushin
{
  class CompositeShape
  {
  public:
    CompositeShape() noexcept;
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    ~CompositeShape();
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    void swap(CompositeShape& other) noexcept;

    void append(const Shape& shape);
    void append(const CompositeShape& other);
    void append(CompositeShape&& other);
    CompositeShape append(const Shape& shape) const;
    CompositeShape append(const CompositeShape& other) const;
    CompositeShape append(CompositeShape&& other) const;

    void preappend(const Shape& shape);
    void preappend(const CompositeShape& other);
    void preappend(CompositeShape&& other);
    CompositeShape preappend(const Shape& shape) const;
    CompositeShape preappend(const CompositeShape& other) const;
    CompositeShape preappend(CompositeShape&& other) const;

    void add(size_t index, const Shape& shape);
    void add(size_t index, const CompositeShape& other);
    void add(size_t index, CompositeShape&& other);
    CompositeShape add(size_t index, const Shape& shape) const;
    CompositeShape add(size_t index, const CompositeShape& other) const;
    CompositeShape add(size_t index, CompositeShape&& other) const;

    size_t merge(const Shape& shape);
    size_t merge(const CompositeShape& other);
    size_t merge(CompositeShape&& other);
    size_t merge(const Shape& shape) const;
    size_t merge(const CompositeShape& other) const;
    size_t merge(CompositeShape&& other) const;
    size_t merge();
    size_t merge() const;

    size_t premerge(const Shape& shape);
    size_t premerge(const CompositeShape& other);
    size_t premerge(CompositeShape&& other);
    size_t premerge(const Shape& shape) const;
    size_t premerge(const CompositeShape& other) const;
    size_t premerge(CompositeShape&& other) const;
    size_t premerge();
    size_t premerge() const;

    size_t mergeAt(size_t index, const Shape& shape);
    size_t mergeAt(size_t index, const CompositeShape& other);
    size_t mergeAt(size_t index, CompositeShape&& other);
    size_t mergeAt(size_t index, const Shape& shape) const;
    size_t mergeAt(size_t index, const CompositeShape& other) const;
    size_t mergeAt(size_t index, CompositeShape&& other) const;
    size_t mergeAt();
    size_t mergeAt() const;

    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(size_t index);
    const Shape& at(size_t index) const;
    Shape& get(size_t index) noexcept;
    const Shape& get(size_t index) const noexcept;

    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;

    double getArea() const;
    rectangle_t getFrameRect() const;
    void scale(double k, point_t p);
    void move(point_t p);
    void move(double dx, double dy);

  private:
    size_t size_;
    Shape** shapes_;
    void insertCopies(size_t index, const Shape* const* src, size_t n);
    void insertOwned(size_t index, CompositeShape& other);
    bool isDuplicate(const Shape* const* src, size_t i) const noexcept;
    size_t countDuplicates(const Shape* const* src, size_t n) const noexcept;
    size_t mergeCopies(size_t index, const Shape* const* src, size_t n);
  };
}
#endif
