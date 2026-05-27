#include <GL/freeglut.h>
#include "draw.h"
#include "algorithm.h"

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
    default:
      break;
  }
}

void drawHighlight(const Shape &s, const Color &c){
  glColor3f(c.r, c.g, c.b);
  drawShapeOutline(s);
}
