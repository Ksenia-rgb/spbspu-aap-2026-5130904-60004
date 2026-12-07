#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>
#include "shape.hpp"

namespace maldonado {
  struct CompositeShape {
    CompositeShape();
    CompositeShape(const CompositeShape &other);
    CompositeShape(CompositeShape &&other) noexcept;
    ~CompositeShape();
    CompositeShape &operator=(const CompositeShape &other);
    CompositeShape &operator=(CompositeShape &&other) noexcept;

    void push_back(Shape *shape);
    void push_back(const Shape *shape);
    void pop_back();
    Shape *at(std::size_t index);
    const Shape *at(std::size_t index) const;
    Shape *operator[](std::size_t index);
    const Shape *operator[](std::size_t index) const;
    bool empty() const noexcept;
    std::size_t size() const noexcept;

    double getArea() const;
    rectangle_t getFrameRect() const;
    void move(const point_t &p);
    void move(double dx, double dy);
    void scale(double k);

  private:
    Shape **shapes_;
    std::size_t size_;
    std::size_t capacity_;

    void reserve(std::size_t newCapacity);
    void clear() noexcept;
    void swap(CompositeShape &other) noexcept;
  };
}

#endif
