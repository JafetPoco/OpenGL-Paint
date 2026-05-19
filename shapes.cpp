#include "shapes.h"
#include "utils.h"

Shape makeLine(Point &start, Point &end){
  Shape s;
  s.type = ShapeType::Line;
  s.localPoints = {start, end};
  s.color.Blue();

  return s;
}
