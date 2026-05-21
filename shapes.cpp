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

std::vector<Point> polyGetPoint(Point &center, Point &startPoint, int r, int numEdges){
  std::vector<Point> v;
  v.push_back(startPoint);
  float startAngle = atan2(startPoint.y - center.y, startPoint.x - center.x);
  float angle = 2.0f * M_PI / numEdges;
  float theta = startAngle;
  for(int i=1; i<numEdges; i++){
    theta += angle;
    int x = static_cast<int>(center.x + (r * cosf(theta)));
    int y = static_cast<int>(center.y + (r * sinf(theta)));
    v.push_back({x, y});
  }

  return v;
}

Shape makePoligon(Point &center, Point &startPoint, int radius, int numEdges){
  Shape s;
  s.type = ShapeType::Polygon;
  s.localPoints = polyGetPoint(center, startPoint, radius, numEdges);
  s.radius = radius;
  s.numEdges = numEdges;

  return s;  
}
