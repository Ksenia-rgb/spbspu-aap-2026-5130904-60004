#include "../common/complexquad.hpp"
#include "../common/concave.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"
#include <cstddef>
#include <iostream>
#include <stdexcept>

namespace {
void printAllShapes(std::ostream &out, const alekseev::Shape *const *shapes,
                    size_t count) {
  double totalArea = 0.0;
  alekseev::rectangle_t overallFrame = shapes[0]->getFrameRect();
  for (size_t i = 0; i < count; ++i) {
    totalArea += shapes[i]->getArea();
    alekseev::printShapeInfo(out, *shapes[i], i);
    overallFrame =
        alekseev::mergeFrames(overallFrame, shapes[i]->getFrameRect());
  }
  out << "Total area = " << totalArea << "\n";
  out << "Overall frame: ";
  alekseev::printFrame(out, overallFrame);
  out << "\n";
}
} // namespace

int main() {
  try {
    alekseev::Rectangle rect({1.0, 1.0}, 4.0, 2.0);
    alekseev::Concave conc({0.0, 0.0}, {6.0, 0.0}, {3.0, 2.0}, {3.0, 6.0});
    alekseev::Complexquad comp({0.0, 0.0}, {4.0, 4.0}, {0.0, 4.0}, {4.0, 0.0});

    const size_t shapeCount = 3;
    alekseev::Shape *shapes[shapeCount] = {&rect, &conc, &comp};

    printAllShapes(std::cout, shapes, shapeCount);

    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    if (!(std::cin >> x >> y >> k) || k <= 0.0) {
      std::cerr << "Invalid scaling parameters\n";
      return 1;
    }

    const alekseev::point_t origin{x, y};
    for (size_t i = 0; i < shapeCount; ++i) {
      alekseev::scaleAtPoint(*shapes[i], origin, k);
    }

    printAllShapes(std::cout, shapes, shapeCount);
  } catch (const std::exception &e) {
    std::cerr << e.what() << "\n";
    return 1;
  }

  return 0;
}
