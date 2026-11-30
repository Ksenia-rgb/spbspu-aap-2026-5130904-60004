#include "base-types.hpp"
#include "shape.hpp"
#include <cmath>
#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace trushin
{
  class Rectangle: public Shape
  {
  private:
    double width_;
    double height_;
    point_t center_;

  public:
    Rectangle(double width, double height, point_t center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  };

  Rectangle::Rectangle(double w, double h, point_t center):
    width_(w),
    height_(h),
    center_(center)
  {
    if (w <= 0.0 || h <= 0.0)
    {
      throw std::invalid_argument("bad parametri");
    }
  }
  double Rectangle::getArea() const
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_t{width_, height_, center_};
  }

  void Rectangle::move(point_t p)
  {
    center_ = p;
  }

  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("bad parametr");
    }
    width_ *= k;
    height_ *= k;
  }

  class Circle: public Shape
  {
  private:
    double radius_;
    point_t center_;

  public:
    Circle(double radius, point_t center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  };

  Circle::Circle(double r, point_t center):
    radius_(r),
    center_(center)
  {
    if (r <= 0.0)
    {
      throw std::invalid_argument("bad parametr");
    }
  }

  double Circle::getArea() const
  {
    return std::acos(-1.0) * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    return rectangle_t{radius_ * 2, radius_ * 2, center_};
  }

  void Circle::move(point_t p)
  {
    center_ = p;
  }

  void Circle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Circle::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("bad parametr");
    }
    radius_ *= k;
  }

  class Bubble: public Shape
  {
  private:
    double radius_;
    point_t necenter_;
    point_t center_;

  public:
    Bubble(double radius, point_t necenter, point_t center);
    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(point_t p) override;
    void move(double dx, double dy) override;
    void scale(double k) override;
  };

  Bubble::Bubble(double r, point_t necentr, point_t center):
    radius_(r),
    necenter_(necentr),
    center_(center)
  {
    const point_t nc = necenter_;
    const point_t c = center;
    const double eps = 1e-9;
    const double dx = std::fabs(nc.x - c.x);
    const double dy = std::fabs(nc.y - c.y);
    if (r <= 0.0 || (dx <= eps && dy <= eps) || (std::sqrt(dx * dx + dy * dy) > r))
    {
      throw std::invalid_argument("bad parametri");
    }
  }

  double Bubble::getArea() const
  {
    return std::acos(-1.0) * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return rectangle_t{radius_ * 2, radius_ * 2, center_};
  }

  void Bubble::move(point_t p)
  {
    const double dx = necenter_.x - center_.x;
    const double dy = necenter_.y - center_.y;
    necenter_ = p;
    center_.x = p.x - dx;
    center_.y = p.y - dy;
  }

  void Bubble::move(double dx, double dy)
  {
    necenter_.x += dx;
    necenter_.y += dy;
    center_.x += dx;
    center_.y += dy;
  }

  void Bubble::scale(double k)
  {
    if (k <= 0.0)
    {
      throw std::invalid_argument("bad parametr");
    }
    radius_ *= k;
    const double dx = center_.x - necenter_.x;
    const double dy = center_.y - necenter_.y;
    center_.x = necenter_.x + dx * k;
    center_.y = necenter_.y + dy * k;
  }

  void scaleFigure(Shape &s, double k, point_t p)
  {
    const point_t f1 = s.getFrameRect().pos;
    s.move(p);
    const point_t f2 = s.getFrameRect().pos;
    s.scale(k);
    s.move(k * (f1.x - f2.x), k * (f1.y - f2.y));
  }

  rectangle_t generalRect(Shape **s, size_t n)
  {
    if (n == 0)
    {
      throw std::invalid_argument("bad argument");
    }
    double max_right = 0;
    double max_left = 0;
    double max_top = 0;
    double max_bottom = 0;
    bool first = true;
    for (size_t i = 0; i < n; ++i)
    {
      const rectangle_t r = s[i]->getFrameRect();
      if (first)
      {
        max_right = r.pos.x + r.width / 2;
        max_left = r.pos.x - r.width / 2;
        max_top = r.pos.y + r.height / 2;
        max_bottom = r.pos.y - r.height / 2;
        first = false;
      }
      else
      {
        if (r.pos.x + r.width / 2 > max_right)
        {
          max_right = r.pos.x + r.width / 2;
        }
        if (r.pos.x - r.width / 2 < max_left)
        {
          max_left = r.pos.x - r.width / 2;
        }
        if (r.pos.y + r.height / 2 > max_top)
        {
          max_top = r.pos.y + r.height / 2;
        }
        if (r.pos.y - r.height / 2 < max_bottom)
        {
          max_bottom = r.pos.y - r.height / 2;
        }
      }
    }
    const double maxHight = max_top - max_bottom;
    const double maxWidth = max_right - max_left;
    const point_t centr{(max_right + max_left) / 2, (max_bottom + max_top) / 2};
    return rectangle_t{maxWidth, maxHight, centr};
  }

  void output(Shape **a, size_t n)
  {
    double sum = 0;
    for (size_t i = 0; i < n; ++i)
    {
      const double area = a[i]->getArea();
      sum += area;
      const rectangle_t rec = a[i]->getFrameRect();
      std::cout << "area = " << area << " Frame = " << "(" << rec.width << ", " << rec.height << ", {" << rec.pos.x
                << ", " << rec.pos.y << "}"
                << ")" << '\n';
    }
    const rectangle_t p = generalRect(a, n);
    std::cout << "summ = " << sum << '\n';
    std::cout << "general frame" << "(" << p.width << ", " << p.height << ", {" << p.pos.x << ", " << p.pos.y << "}"
              << ")" << '\n';
  }
}

int main()
{
  const double rectWidth = 4.0;
  const double rectHeight = 2.0;
  const double circleRadius = 3.0;
  const double circleX = -2.0;
  const double circleY = 5.0;
  const double bubbleRadius = 2.0;
  trushin::Shape *shapes[3] = {};
  try
  {
    shapes[0] = new trushin::Rectangle(rectWidth, rectHeight, {1.0, 1.0});
    shapes[1] = new trushin::Circle(circleRadius, {circleX, circleY});
    shapes[2] = new trushin::Bubble(bubbleRadius, {1.0, 0.0}, {0.0, 0.0});
    std::cout << "before" << '\n';
    trushin::output(shapes, 3);
    double x = 0;
    double y = 0;
    double k = 0;
    std::cin >> x >> y >> k;
    if (std::cin.fail() || k <= 0)
    {
      std::cerr << "bad input" << '\n';
      for (size_t i = 0; i < 3; ++i)
      {
        delete shapes[i];
      }
      return 1;
    }
    const trushin::point_t j{x, y};
    for (size_t i = 0; i < 3; ++i)
    {
      trushin::scaleFigure(*shapes[i], k, j);
    }
    std::cout << "after" << '\n';
    trushin::output(shapes, 3);
    for (size_t i = 0; i < 3; ++i)
    {
      delete shapes[i];
    }
  }
  catch (...)
  {
    for (size_t i = 0; i < 3; ++i)
    {
      delete shapes[i];
    }
    std::cerr << "error" << '\n';
    return 1;
  }
}
