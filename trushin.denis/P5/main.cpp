#include "base-types.hpp"
#include "shape.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>

namespace trushin {
  class Rectangle : public Shape {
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

  Rectangle::Rectangle(double w, double h, point_t center)
      : width_(w), height_(h), center_(center)
  {
    if (w <= 0.0 || h <= 0.0) {
      throw std::invalid_argument("bad parametri");
    }
  }
  double Rectangle::getArea() const { return width_ * height_; }

  rectangle_t Rectangle::getFrameRect() const
  {
    return rectangle_t{width_, height_, center_};
  }

  void Rectangle::move(point_t p) { center_ = p; }

  void Rectangle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0) {
      throw std::invalid_argument("bad parametr");
    }
    width_ *= k;
    height_ *= k;
  }

  class Circle : public Shape {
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

  Circle::Circle(double r, point_t center) : radius_(r), center_(center)
  {
    if (r <= 0.0) {
      throw std::invalid_argument("bad parametr");
    }
  }

  double Circle::getArea() const
  {
    return std::atan(1.0) * 4.0 * radius_ * radius_;
  }

  rectangle_t Circle::getFrameRect() const
  {
    return rectangle_t{radius_ * 2, radius_ * 2, center_};
  }

  void Circle::move(point_t p) { center_ = p; }

  void Circle::move(double dx, double dy)
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Circle::scale(double k)
  {
    if (k <= 0.0) {
      throw std::invalid_argument("bad parametr");
    }
    radius_ *= k;
  }

  class Bubble : public Shape {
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

  Bubble::Bubble(double r, point_t necentr, point_t center)
      : radius_(r), necenter_(necentr), center_(center)
  {
    point_t nc = necenter_;
    point_t c = center;
    double exp = 1e-9;
    double dx = std::fabs(nc.x - c.x);
    double dy = std::fabs(nc.y - c.y);
    if (r <= 0.0 || (dx <= exp && dy <= exp) ||
        (std::sqrt(dx * dx + dy * dy) > r)) {
      throw std::invalid_argument("bad parametri");
    }
  }

  double Bubble::getArea() const
  {
    return std::atan(1.0) * 4.0 * radius_ * radius_;
  }

  rectangle_t Bubble::getFrameRect() const
  {
    return rectangle_t{radius_ * 2, radius_ * 2, center_};
  }

  void Bubble::move(point_t p)
  {
    double dx = necenter_.x - center_.x;
    double dy = necenter_.y - center_.y;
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
    if (k <= 0.0) {
      throw std::invalid_argument("bad parametr");
    }
    radius_ *= k;
    double dx = center_.x - necenter_.x;
    double dy = center_.y - necenter_.y;
    center_.x = necenter_.x + dx * k;
    center_.y = necenter_.y + dy * k;
  }

  void scaleFigure(Shape &s, double k, point_t p)
  {
    point_t f1 = s.getFrameRect().pos;
    s.move(p);
    point_t f2 = s.getFrameRect().pos;
    s.scale(k);
    s.move(k * (f1.x - f2.x), k * (f1.y - f2.y));
  }

  rectangle_t generalRect(Shape **s, size_t n)
  {
    if (n == 0) {
      throw std::invalid_argument("bad argument");
    }
    double maxRight = 0;
    double maxLeght = 0;
    double maxTop = 0;
    double maxBot = 0;
    bool first = true;
    for (size_t i = 0; i < n; ++i) {
      rectangle_t r = s[i]->getFrameRect();
      if (first) {
        maxRight = r.pos.x + r.width / 2;
        maxLeght = r.pos.x - r.width / 2;
        maxTop = r.pos.y + r.height / 2;
        maxBot = r.pos.y - r.height / 2;
        first = false;
      } else {
        if (r.pos.x + r.width / 2 > maxRight) {
          maxRight = r.pos.x + r.width / 2;
        }
        if (r.pos.x - r.width / 2 < maxLeght) {
          maxLeght = r.pos.x - r.width / 2;
        }
        if (r.pos.y + r.height / 2 > maxTop) {
          maxTop = r.pos.y + r.height / 2;
        }
        if (r.pos.y - r.height / 2 < maxBot) {
          maxBot = r.pos.y - r.height / 2;
        }
      }
    }
    double maxHight = maxTop - maxBot;
    double maxWidth = maxRight - maxLeght;
    point_t centr{(maxRight + maxLeght) / 2, (maxBot + maxTop) / 2};
    return rectangle_t{maxWidth, maxHight, centr};
  }

  void output(Shape **a, size_t n)
  {
    double sum = 0;
    for (size_t i = 0; i < n; ++i) {
      double Area = a[i]->getArea();
      sum += Area;
      rectangle_t rec = a[i]->getFrameRect();
      std::cout << "area = " << Area << " Frame = " << "(" << rec.width << ", "
                << rec.height << ", {" << rec.pos.x << ", " << rec.pos.y << "}"
                << ")" << '\n';
    }
    rectangle_t p = generalRect(a, n);
    std::cout << "summ = " << sum << '\n';
    std::cout << "general frame" << "(" << p.width << ", " << p.height << ", {"
              << p.pos.x << ", " << p.pos.y << "}"
              << ")" << '\n';
  }
}

int main()
{
  trushin::Shape *shapes[3] = {};
  try {
    shapes[0] = new trushin::Rectangle(4.0, 2.0, {1.0, 1.0});
    shapes[1] = new trushin::Circle(3.0, {-2.0, 5.0});
    shapes[2] = new trushin::Bubble(2.0, {1.0, 0.0}, {0.0, 0.0});
    std::cout << "before" << '\n';
    trushin::output(shapes, 3);
    double x = 0;
    double y = 0;
    double k = 0;
    std::cin >> x >> y >> k;
    if (std::cin.fail() || k <= 0) {
      std::cerr << "bad input" << '\n';
      for (size_t i = 0; i < 3; ++i) {
        delete shapes[i];
      }
      return 1;
    }
    trushin::point_t j{x, y};
    for (size_t i = 0; i < 3; ++i) {
      trushin::scaleFigure(*shapes[i], k, j);
    }
    std::cout << "after" << '\n';
    trushin::output(shapes, 3);
    for (size_t i = 0; i < 3; ++i) {
      delete shapes[i];
    }
  } catch (...) {
    for (size_t i = 0; i < 3; ++i) {
      delete shapes[i];
    }
    std::cerr << "error" << '\n';
    return 1;
  }
}
