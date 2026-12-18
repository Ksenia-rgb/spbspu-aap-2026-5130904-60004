#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/complexquad.hpp"
#include "../common/concave.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "../common/shape.hpp"

namespace {
  void printAllShapes(std::ostream & out, const alekseev::Shape * const * shapes, size_t count)
  {
    double total_area = 0.0;
    alekseev::rectangle_t overall_frame = shapes[0]->getFrameRect();
    for (size_t i = 0; i < count; ++i) {
      total_area += shapes[i]->getArea();
      alekseev::printShapeInfo(out, *shapes[i], i);
      overall_frame = alekseev::mergeFrames(overall_frame, shapes[i]->getFrameRect());
    }
    out << "Total area = " << total_area << "\n";
    out << "Overall frame: ";
    alekseev::printFrame(out, overall_frame);
    out << "\n";
  }
}

int main()
{
  try {
    const double rect_w = 4.0;
    const double rect_h = 2.0;
    alekseev::Rectangle rect({1.0, 1.0}, rect_w, rect_h);

    const double conc_x = 3.0;
    const double conc_y_inner = 2.0;
    const double conc_max = 6.0;
    alekseev::Concave conc({0.0, 0.0}, {conc_max, 0.0}, {conc_x, conc_y_inner}, {conc_x, conc_max});

    const double comp_size = 4.0;
    alekseev::Complexquad comp({0.0, 0.0}, {comp_size, comp_size}, {0.0, comp_size}, {comp_size, 0.0});

    const size_t shape_count = 3;
    alekseev::Shape * shapes[shape_count] = {&rect, &conc, &comp};

    printAllShapes(std::cout, shapes, shape_count);

    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    if (!(std::cin >> x >> y >> k) || k <= 0.0) {
      std::cerr << "Invalid scaling parameters\n";
      return 1;
    }

    const alekseev::point_t origin{x, y};
    for (size_t i = 0; i < shape_count; ++i) {
      alekseev::scaleAtPoint(*shapes[i], origin, k);
    }

    printAllShapes(std::cout, shapes, shape_count);
  } catch (const std::exception & e) {
    std::cerr << e.what() << "\n";
    return 1;
  }

  return 0;
}
