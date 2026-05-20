#ifndef SHAPES_H
#define SHAPES_H

#include "utils.h"
#include <vector>

enum class ShapeType{
  Point,
  Line,
  Circle
};

struct Shape{
  ShapeType type;
  std::vector<Point> localPoints;
  int radius;
  Color color;

};

Shape makeLine(Point &start, Point &end);
Shape makeCircle(Point &center, int radius);
Shape makeRectangle(Point &maxCorner, Point &minCorner);
Shape makePoligon(Point &center, int radius);

#endif

