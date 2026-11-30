#include <algorithm>
#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "base-type.hpp"
#include "rectangle.hpp"
#include "ring.hpp"
#include "rubber.hpp"
#include "shape.hpp"

namespace fomin {
  rectangle_t getCommonFrame(const Shape *const *shapes, std::size_t count);
  void printShapeInfo(const Shape *const *shapes, std::size_t count);
  void scalingShapesToScalePoint(Shape *const *shapes, std::size_t count, const point_t &scale_pos, double factor);
} // namespace fomin
int main()
{
  try {
    fomin::Rectangle rect({0.0, 0.0}, 4.0, 6.0);
    fomin::Ring ring({5.0, 5.0}, 4.0, 2.0);
    fomin::Rubber rubber({-3.0, -3.0}, 5.0, {-1.0, -3.0}, 1.5);
    const std::size_t shapes_count = 3;
    fomin::Shape *shapes[shapes_count] = {&rect, &ring, &rubber};
    std::cout << "Before scaling:" << "\n";
    fomin::printShapeInfo(shapes, shapes_count);
    std::cout << "Enter scale center and scale factor:" << "\n";
    fomin::point_t scaleCenter{0.0, 0.0};
    double factor = 0.0;

    if (!(std::cin >> scaleCenter.x >> scaleCenter.y >> factor)) {
      std::cerr << "Invalid input format \n";
      return 1;
    }
    if (factor <= 0.0) {
      std::cerr << "Scale factor must be more than zero \n";
      return 1;
    }
    fomin::scalingShapesToScalePoint(shapes, shapes_count, scaleCenter, factor);
    std::cout << "after scaling \n";
    fomin::printShapeInfo(shapes, shapes_count);
  } catch (const std::exception &e) {
    std::cerr << "Error:" << e.what() << "\n";
    return 1;
  }
  return 0;
}

namespace fomin {
  rectangle_t getCommonFrame(const Shape *const *shapes, std::size_t count)
  {
    if (count == 0 || shapes == nullptr) {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t first_frame = shapes[0]->getFrameRectangle();
    double minX = first_frame.pos.x - first_frame.width / 2.0;
    double maxX = first_frame.pos.x + first_frame.width / 2.0;
    double minY = first_frame.pos.y - first_frame.height / 2.0;
    double maxY = first_frame.pos.y + first_frame.height / 2.0;
    for (std::size_t i = 1; i < count; ++i) {
      rectangle_t frame = shapes[i]->getFrameRectangle();
      minX = std::min(minX, frame.pos.x - frame.width / 2.0);
      maxX = std::max(maxX, frame.pos.x + frame.width / 2.0);
      minY = std::min(minY, frame.pos.y - frame.height / 2.0);
      maxY = std::max(maxY, frame.pos.y + frame.height / 2.0);
    }
    double frameHeight = maxY - minY;
    double frameWidth = maxX - minX;
    point_t frameCenter = {minX + frameWidth / 2.0, minY + frameHeight / 2.0};
    return {frameWidth, frameHeight, frameCenter};
  }
  void printShapeInfo(const Shape *const *shapes, std::size_t count)
  {
    double totalArea = 0.0;
    for (std::size_t i = 0; i < count; i++) {
      double area = shapes[i]->getArea();
      rectangle_t frame = shapes[i]->getFrameRectangle();
      totalArea += area;
      std::cout << "Shape #" << (i + 1) << "," << "Area = " << area << ", "
                << "FrameRectangle = {width: " << frame.width << ", "
                << "height: " << frame.height << " center:{" << frame.pos.x << "," << frame.pos.y << "}}" << "\n";
    }
    rectangle_t commonFrame = getCommonFrame(shapes, count);
    std::cout << "Total area: " << totalArea << "\n"
              << "Common frameRectangle: {width: " << commonFrame.width << " height: " << commonFrame.height
              << " center:{" << commonFrame.pos.x << "," << commonFrame.pos.y << "}}" << "\n";
  }
  void scalingShapesToScalePoint(Shape *const *shapes, std::size_t count, const point_t &scale_pos, double factor)
  {
    for (std::size_t i = 0; i < count; ++i) {
      rectangle_t oldFrame = shapes[i]->getFrameRectangle();
      shapes[i]->move(scale_pos);
      rectangle_t newFrame = shapes[i]->getFrameRectangle();
      double dx = (oldFrame.pos.x - newFrame.pos.x) * factor;
      double dy = (oldFrame.pos.y - newFrame.pos.y) * factor;
      shapes[i]->scale(factor);
      shapes[i]->move(dx, dy);
    }
  }
} // namespace fomin
