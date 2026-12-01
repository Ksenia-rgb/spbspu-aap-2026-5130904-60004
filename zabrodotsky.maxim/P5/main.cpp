#include "concave.hpp"
#include "triangle.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>

namespace {
constexpr double INF = 1e18;
}

void print(zabrodotsky::Shape **s, size_t n) {
  double area = 0;
  double min_x = INF;
  double max_x = -INF;
  double min_y = INF;
  double max_y = -INF;
  for (size_t i = 0; i < n; ++i) {
    const auto r = s[i]->getFrameRect();
    area += s[i]->getArea();
    std::cout << "Area: " << s[i]->getArea() << " | Frame: " << r.width << "x"
              << r.height << " (" << r.pos.x << ", " << r.pos.y
              << ")
                 ";
        min_x = std::min(min_x, r.pos.x - r.width / 2);
    max_x = std::max(max_x, r.pos.x + r.width / 2);
    min_y = std::min(min_y, r.pos.y - r.height / 2);
    max_y = std::max(max_y, r.pos.y + r.height / 2);
  }
  std::cout << "Total area: " << area << " | All Frame: " << (max_x - min_x)
            << "x" << (max_y - min_y) << " (" << (min_x + max_x) / 2 << ", "
            << (min_y + max_y) / 2
            << ")
               ";
}

void scaleAll(zabrodotsky::Shape **s, size_t n, zabrodotsky::point_t o,
              double k) {
  for (size_t i = 0; i < n; ++i) {
    const auto p1 = s[i]->getFrameRect().pos;
    s[i]->move(o);
    const auto p2 = s[i]->getFrameRect().pos;
    s[i]->scale(k);
    s[i]->move((p1.x - p2.x) * k, (p1.y - p2.y) * k);
  }
}

int main() {
  zabrodotsky::Shape *s[2] = {nullptr, nullptr};
  int code = 0;
  try {
    s[0] = new zabrodotsky::Triangle({0, 0}, {4, 0}, {0, 3});
    s[1] = new zabrodotsky::Concave({0, 0}, {4, 0}, {1, 1}, {0, 4});

    print(s, 2);
    zabrodotsky::point_t o{};
    double k = 0;
    if (!(std::cin >> o.x >> o.y >> k) || k <= 0) {
      throw std::invalid_argument("Bad input");
    }
    scaleAll(s, 2, o, k);
    print(s, 2);
  } catch (const std::exception &e) {
    std::cerr << e.what()
              << "
                 ";
        code = 1;
  }
  for (auto p : s) {
    delete p;
  }
  return code;
}
