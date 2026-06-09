#include "shapes.h"
#include "utils.h"
#include <cmath>
#include <vector>

Shape makeLine(Point &start, Point &end){
  Shape s;
  s.type = ShapeType::Line;
  s.localPoints = {start, end};
  s.color.White();

  return s;
}

Shape makeCircle(Point &center, int radius){
  Shape s;
  s.type = ShapeType::Circle;
  s.localPoints = {center};
  s.radius = radius;
  s.color.White();

  return s;
}

Shape makeRectangle(Point &minCorner, Point &maxCorner){
  Shape s;
  s.type = ShapeType::Rect;
  s.localPoints = {maxCorner, minCorner};
  s.color.White();
  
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
  s.color.White();

  return s;  
}

bool pointInPolygon(const std::vector<Point>& poly, const Point& p) {
  bool inside = false;
  for (size_t i = 0, j = poly.size() - 1; i < poly.size(); j = i++){
    const Point &pi = poly[i];
    const Point &pj = poly[j];

    const bool intersect = ((pi.y > p.y) != (pj.y > p.y)) &&
      (p.x < (pj.x - pi.x) * (p.y - pi.y) / (pj.y - pi.y + 0.0001f) + pi.x);
    if (intersect){
      inside = !inside;
    }
  }
  return inside;
}

Shape makeFreePoly(const std::vector<Point> &points){
  Shape s;
  s.type = ShapeType::FreePoly;
  s.localPoints = points;
  s.color.White();

  return s;
}

bool hitShape(Shape &s, Point &p, float epsilon){
  if(s.type == ShapeType::Circle){
    const Point center = s.localPoints[0]; 
    const int radius = s.radius;
    return length(p - center) <= (radius + epsilon);
  }
  const std::vector<Point> points = s.localPoints;
  if(s.type == ShapeType::Line){
    return distanceToSegment(p, points[0], points[1]) <= epsilon;
  }
  if(s.type == ShapeType::Rect){
    const Point max = points[0];
    const Point min = points[1];
    return (p.x <= max.x) && (p.x >= min.x) && (p.y <= max.y) && (p.y >= min.y);
  }

  if(pointInPolygon(points, p)){
    return true;
  }
  return false;
}


void updatePoints(Shape &s){
  Mat3 m = s.transform.transformMatrix();
  for(Point &p : s.localPoints){
    p = apply(m, p);
  }

  s.transform.rotation = 0.0f;
  s.transform.position = {0, 0};
  s.transform.scaleV = 0.0f;
}

