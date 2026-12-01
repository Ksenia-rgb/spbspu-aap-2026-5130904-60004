#include "concave.hpp"
#include "triangle.hpp"
#include <algorithm>
#include <iostream>

void print(zabrodotsky::Shape **s, size_t n) {
  double area = 0, minX = 1e18, maxX = -1e18, minY = 1e18, maxY = -1e18;
  for (size_t i = 0; i < n; ++i) {
    auto r = s[i]->getFrameRect();
    area += s[i]->getArea();
    std::cout << "Area: " << s[i]->getArea() << " | Frame: " << r.width << "x"
              << r.height << " (" << r.pos.x << ", " << r.pos.y << ")\n";
    minX = std::min(minX, r.pos.x - r.width / 2);
    maxX = std::max(maxX, r.pos.x + r.width / 2);
    minY = std::min(minY, r.pos.y - r.height / 2);
    maxY = std::max(maxY, r.pos.y + r.height / 2);
  }
  std::cout << "Total area: " << area << " | All Frame: " << (maxX - minX)
            << "x" << (maxY - minY) << " (" << (minX + maxX) / 2 << ", "
            << (minY + maxY) / 2 << ")\n";
}

void scaleAll(zabrodotsky::Shape **s, size_t n, zabrodotsky::point_t o,
              double k) {
  for (size_t i = 0; i < n; ++i) {
    auto p1 = s[i]->getFrameRect().pos;
    s[i]->move(o);
    auto p2 = s[i]->getFrameRect().pos;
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
    if (!(std::cin >> o.x >> o.y >> k) || k <= 0)
      throw std::invalid_argument("Bad input");
    scaleAll(s, 2, o, k);
    print(s, 2);
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    code = 1;
  }
  for (auto p : s)
    delete p;
  return code;
}
