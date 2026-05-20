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

Shape makeRectangle(Point &minCorner, Point &maxCorner){
  Shape s;
  s.type = ShapeType::Rect;
  s.localPoints = {maxCorner, minCorner};
  
  return s;
}

Shape makePoligon(Point &center, int radius, int numEdges){
  Shape s;
  s.type = ShapeType::Polygon;
  s.localPoints = {center};
  s.radius = radius;
  s.numEdges = numEdges;

  return s;  
}
