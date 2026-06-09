#include <GL/freeglut.h>
#include <GL/gl.h>
#include <algorithm>
#include "draw.h"
#include "algorithm.h"
#include "shapes.h"

void DrawLine(Shape lineShape){
  line(lineShape.localPoints[0], lineShape.localPoints[1]);
}

void DrawCircle(Shape circleShape){
  circle(circleShape.localPoints[0], circleShape.radius);
}

void DrawRect(Shape rectShape){
  Point p1 = rectShape.localPoints[0];
  Point p3 = rectShape.localPoints[1];
  Point p2(p3.x, p1.y);
  Point p4(p1.x, p3.y);
  line(p1, p2);
  line(p2, p3);
  line(p3, p4);
  line(p4, p1);
}

void DrawPoly(Shape polyShape){
  int i;
  for(i=0; i<polyShape.numEdges-1; i++){
    line(polyShape.localPoints[i], polyShape.localPoints[i+1]);
  }
  line(polyShape.localPoints[i], polyShape.localPoints[0]);
}

void DrawFreePoly(Shape freePolyShape){
  int i;
  for(i=0; i<freePolyShape.localPoints.size()-1; i++){
    line(freePolyShape.localPoints[i], freePolyShape.localPoints[i+1]);
  }
}

void drawShapeOutline(const Shape &s){
  switch (s.type) {
    case ShapeType::Line:
      DrawLine(s);
      break;
    case ShapeType::Circle:
      DrawCircle(s);
      break;
    case ShapeType::Rect:
      DrawRect(s);
      break;
    case ShapeType::Polygon:
      DrawPoly(s);
    case ShapeType::FreePoly:
      DrawFreePoly(s);
      break;
    default:
      break;
  }
}

void drawHighlight(const Shape &s, const Color &c){
  glColor3f(c.r, c.g, c.b);
  drawShapeOutline(s);
}

void drawFillShape(const Shape &s){
  std::vector<Point> points = s.localPoints;
  glColor3f(s.color.r, s.color.g, s.color.b);


  int minY = points[0].y, maxY = points[0].y;
  for (const auto& p : points) {
    if (p.y < minY) minY = p.y;
    if (p.y > maxY) maxY = p.y;
  }

  for (int y = minY; y <= maxY; y++) {
    std::vector<int> intersections;

    for (size_t i = 0; i < points.size(); i++) {
      const Point& v1 = points[i];
      const Point& v2 = points[(i + 1) % points.size()];

      // Ignorar bordes horizontales
      if (v1.y == v2.y) continue;

      // Verificar cruce
      if ((v1.y > y) != (v2.y > y)) {
        int x = v1.x + (y - v1.y) * (v2.x - v1.x) / (v2.y - v1.y);
        intersections.push_back(x);
      }
    }

    std::sort(intersections.begin(), intersections.end());

    for (size_t i = 0; i < intersections.size(); i += 2) {
      if (i + 1 < intersections.size()) {
        line({intersections[i], y}, {intersections[i+1], y});
      }
    }
  }
}
