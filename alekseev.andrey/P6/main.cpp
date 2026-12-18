#include <cstddef>
#include <iostream>
#include <stdexcept>
#include "../common/complexquad.hpp"
#include "../common/concave.hpp"
#include "../common/rectangle.hpp"
#include "../common/shape-utils.hpp"
#include "composite-shape.hpp"

namespace {
  void printCompositeInfo(std::ostream & out, const alekseev::CompositeShape & comp)
  {
    if (comp.empty()) {
      out << "CompositeShape is empty\n";
      return;
    }
    double total_area = 0.0;
    alekseev::rectangle_t overall_frame = comp.first().getFrameRect();
    for (size_t i = 0; i < comp.size(); ++i) {
      const alekseev::Shape & shape = comp.get(i);
      total_area += shape.getArea();
      alekseev::printShapeInfo(out, shape, i);
      overall_frame = alekseev::mergeFrames(overall_frame, shape.getFrameRect());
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
    alekseev::Complexquad quad({0.0, 0.0}, {comp_size, comp_size}, {0.0, comp_size}, {comp_size, 0.0});

    alekseev::CompositeShape shapes;
    shapes.append(&rect);
    shapes.append(&conc);
    shapes.preappend(&quad);

    printCompositeInfo(std::cout, shapes);

    double x = 0.0;
    double y = 0.0;
    double k = 0.0;
    if (!(std::cin >> x >> y >> k) || k <= 0.0) {
      std::cerr << "Invalid scaling parameters\n";
      return 1;
    }

    const alekseev::point_t origin{x, y};
    for (size_t i = 0; i < shapes.size(); ++i) {
      alekseev::scaleAtPoint(shapes.get(i), origin, k);
    }

    printCompositeInfo(std::cout, shapes);
  } catch (const std::exception & e) {
    std::cerr << e.what() << "\n";
    return 1;
  }

  return 0;
}
