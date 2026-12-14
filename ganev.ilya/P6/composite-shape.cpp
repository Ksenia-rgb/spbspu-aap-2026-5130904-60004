#include "composite-shape.hpp"
#include "../common/shape.hpp"
#include <iostream>

Composit::Composit():
  list_(nullptr),
  size_(0)
{}

Composit::Composit(const Composit& other):
  list_(new Shape*[other.size_]),
  size_(0)
{
  try
  {
    for (int i = 0; i < other.size_; i++)
    {
      list_[i] = other.list_[i]->clone();
      size_++;
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

Composit::Composit(Composit&& other):
  list_(other.list_),
  size_(other.size_)
{
  other.list_ = nullptr;
  other.size_ = 0;
}

Composit& Composit::operator=(const Composit& other)
{
  Composit tmp(other);
  return *this = std::move(tmp);
}

Composit& Composit::operator=(Composit&& other)
{
  if (this != &other)
  {
    clear();
    list_ = other.list_;
    size_ = other.size_;
    other.list_ = nullptr;
    other.size_ = 0;
  }

  return *this;
}

Composit::~Composit()
{
  clear();
}

void Composit::add(Shape* shape, int index)
{
  Shape** const tmp = new Shape*[size_ + 1];
  for (int i = 0; i < index; i++)
  {
    tmp[i] = list_[i];
  }
  tmp[index] = shape;
  for (int i = index; i < size_; i++)
  {
    tmp[i + 1] = list_[i];
  }
  delete[] list_;
  list_ = tmp;
  size_++;
}

void Composit::preappend(Shape* shape)
{
  add(shape, 0);
}

void Composit::append(Shape* shape)
{
  add(shape, size_);
}

Shape& Composit::last()
{
  return *list_[size_ - 1];
}

const Shape& Composit::last() const
{
  return *list_[size_ - 1];
}

Shape& Composit::first()
{
  return *list_[0];
}

const Shape& Composit::first() const
{
  return *list_[0];
}

Shape& Composit::at(int index)
{
  if (index < 0 || index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return *list_[index];
}

const Shape& Composit::at(int index) const
{
  if (index < 0 || index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  return *list_[index];
}

Shape& Composit::get(int index)
{
  return *list_[index];
}

const Shape& Composit::get(int index) const
{
  return *list_[index];
}

void Composit::remove(int index)
{
  if (index < 0 || index >= size_)
  {
    throw std::out_of_range("Index out of range");
  }
  Shape** const tmp = new Shape*[size_ - 1];
  for (int i = 0; i < index; i++)
  {
    tmp[i] = list_[i];
  }
  for (int i = index + 1; i < size_; i++)
  {
    tmp[i - 1] = list_[i];
  }
  delete list_[index];
  delete[] list_;
  list_ = tmp;
  size_--;
}

void Composit::dropFirst()
{
  if (empty())
  {
    throw std::logic_error("Shape is empty");
  }
  return remove(0);
}

void Composit::dropLast()
{
  if (empty())
  {
    throw std::logic_error("Shape is empty");
  }
  return remove(size_ - 1);
}

void Composit::clear()
{
  for (int i = 0; i < size_; i++)
  {
    delete list_[i];
  }
  delete[] list_;
  list_ = nullptr;
  size_ = 0;
}

int Composit::size() const
{
  return size_;
}

bool Composit::empty() const
{
  return size_ == 0;
}
