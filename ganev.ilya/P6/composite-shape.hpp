#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include "../common/shape.hpp"

class Composit
{
public:
  Composit();
  Composit(const Composit&);
  Composit(Composit&&);

  Composit& operator=(const Composit&);
  Composit& operator=(Composit&&);

  ~Composit();

  void preappend(Shape* shape);
  void append(Shape* shape);

  void add(Shape* shape, int index);

  Shape& last();
  const Shape& last() const;
  Shape& first();
  const Shape& first() const;

  Shape& at(int index);
  const Shape& at(int index) const;
  Shape& get(int index);
  const Shape& get(int index) const;

  void remove(int index);

  void dropFirst();
  void dropLast();
  void clear();
  int size() const;
  bool empty() const;

private:
  Shape** list_;
  int size_;
};

#endif
