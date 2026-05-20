#include "shapes.h"
#include "utils.h"
#include <cmath>
#include <vector>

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

std::vector<Point> polyGetPoint(Point &center, int r, int numEdges){
  std::vector<Point> v;
  float angle = 2.0f * M_PI / numEdges;
  for(int i=0; i<numEdges; i++){
    float theta = angle * i;
    int x = static_cast<int>(center.x + (r * cosf(theta)));
    int y = static_cast<int>(center.y + (r * sinf(theta)));
    v.push_back({x, y});
  }

  return v;
}

Shape makePoligon(Point &center, int radius, int numEdges){
  Shape s;
  s.type = ShapeType::Polygon;
  s.localPoints = polyGetPoint(center, radius, numEdges);
  s.radius = radius;
  s.numEdges = numEdges;

  return s;  
}
