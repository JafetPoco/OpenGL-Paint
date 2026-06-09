#ifndef SHAPES_H
#define SHAPES_H

#include "math.h"
#include "utils.h"
#include <vector>

enum class ShapeType{
  Point,
  Line,
  Circle,
  Rect,
  Polygon,
  FreePoly
};

struct Shape{
  ShapeType type;
  std::vector<Point> localPoints;
  int radius;
  int numEdges;
  Color color;
  Transform transform;
};

Shape makeLine(Point &start, Point &end);
Shape makeCircle(Point &center, int radius);
Shape makeRectangle(Point &minCorner, Point &maxCorner);
Shape makePoligon(Point &center, Point&startPoint, int radius, int numEdges);
Shape makeFreePoly(std::vector<Point> &points);

bool hitShape(Shape &s, Point &p, float epsilon);
void updatePoints(Shape &s);

#endif

