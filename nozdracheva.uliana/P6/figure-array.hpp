#ifndef FIGURE_ARRAY_HPP
#define FIGURE_ARRAY_HPP

#include "shape.hpp"
#include <cstddef>
#include <memory>
#include <utility>

namespace nozdracheva
{
  class FigureArray
  {
  public:
    FigureArray();
    FigureArray(const FigureArray& other);
    FigureArray(FigureArray&& other) noexcept;
    FigureArray& operator=(const FigureArray& other);
    FigureArray& operator=(FigureArray&& other) noexcept;
    virtual ~FigureArray();

    std::size_t size() const noexcept;
    bool empty() const noexcept;
    Shape& first();
    const Shape& first() const;
    Shape& last();
    const Shape& last() const;
    Shape& at(std::size_t index);
    const Shape& at(std::size_t index) const;
    Shape& get(std::size_t index);
    const Shape& get(std::size_t index) const;

    void add(std::size_t index, const Shape& shape);
    void add(std::size_t index, const std::shared_ptr< Shape >& shape);
    void add(std::size_t index, const FigureArray& other);
    void add(std::size_t index, FigureArray&& other);
    FigureArray add(std::size_t index, const FigureArray& other) const;
    FigureArray add(std::size_t index, FigureArray&& other) const;

    void append(const Shape& shape);
    void append(const std::shared_ptr< Shape >& shape);
    void append(const FigureArray& other);
    void append(FigureArray&& other);
    FigureArray append(const FigureArray& other) const;
    FigureArray append(FigureArray&& other) const;

    void preappend(const Shape& shape);
    void preappend(const std::shared_ptr< Shape >& shape);
    void preappend(const FigureArray& other);
    void preappend(FigureArray&& other);
    FigureArray preappend(const FigureArray& other) const;
    FigureArray preappend(FigureArray&& other) const;

    // merge methods return how many duplicate addresses were removed.
    std::size_t merge();
    std::pair< FigureArray, std::size_t > merge() const;
    std::size_t merge(const Shape& shape);
    std::size_t merge(const std::shared_ptr< Shape >& shape);
    std::size_t merge(const FigureArray& other);
    std::size_t merge(FigureArray&& other);
    std::pair< FigureArray, std::size_t > merge(const FigureArray& other) const;
    std::pair< FigureArray, std::size_t > merge(FigureArray&& other) const;

    std::size_t premerge();
    std::pair< FigureArray, std::size_t > premerge() const;
    std::size_t premerge(const Shape& shape);
    std::size_t premerge(const std::shared_ptr< Shape >& shape);
    std::size_t premerge(const FigureArray& other);
    std::size_t premerge(FigureArray&& other);
    std::pair< FigureArray, std::size_t > premerge(const FigureArray& other) const;
    std::pair< FigureArray, std::size_t > premerge(FigureArray&& other) const;

    std::size_t mergeAt(std::size_t index);
    std::pair< FigureArray, std::size_t > mergeAt(std::size_t index) const;
    std::size_t mergeAt(std::size_t index, const Shape& shape);
    std::size_t mergeAt(std::size_t index, const std::shared_ptr< Shape >& shape);
    std::size_t mergeAt(std::size_t index, const FigureArray& other);
    std::size_t mergeAt(std::size_t index, FigureArray&& other);
    std::pair< FigureArray, std::size_t > mergeAt(std::size_t index, const FigureArray& other) const;
    std::pair< FigureArray, std::size_t > mergeAt(std::size_t index, FigureArray&& other) const;

    void remove(std::size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;

    std::shared_ptr< Shape > share(std::size_t index) const;

  private:
    std::shared_ptr< Shape >* shapes_;
    std::size_t size_;

    void swap(FigureArray& other) noexcept;
    void insertOne(std::size_t index, const std::shared_ptr< Shape >& shape);
    void insertMove(std::size_t index, FigureArray&& other);
    bool contains(const Shape* shape) const noexcept;
    std::size_t mergeAtImpl(std::size_t index, FigureArray&& other);
  };
}

#endif
