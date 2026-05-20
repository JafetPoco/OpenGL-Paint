#include "shapes.h"
#include "utils.h"

Shape makeLine(Point &start, Point &end){
  Shape s;
  s.type = ShapeType::Line;
  s.localPoints = {start, end};
  s.color.Blue();

  return s;
}

Shape makeCircle(Point &center, int radius){
  Shape s;
  s.type = ShapeType::Circle;
  s.localPoints = {center};
  s.radius = radius;

  return s;
}
