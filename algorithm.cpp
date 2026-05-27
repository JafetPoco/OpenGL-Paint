#include <GL/freeglut.h>
#include "algorithm.h"

void line(const Point &start, const Point &end){
  int x0 = start.x, y0 = start.y;
  int x1 = end.x, y1 = end.y;

  int dx = x1 - x0;
  int dy = y1 - y0;

  int stepX = (dx >= 0) ? 1 : -1;
  int stepY = (dy >= 0) ? 1 : -1;

  dx = abs(dx);
  dy = abs(dy);

  glBegin(GL_POINTS);

  if (dx >= dy) {  // Pendiente <= 1
    int p = 2 * dy - dx;
    int y = y0;

    for (int x = x0; x != x1; x += stepX) {
      glVertex2i(x, y);
      if (p <= 0) {
        p += 2 * dy;
      } else {
        p += 2 * (dy - dx);
        y += stepY;
      }
    }
  } else {  // Pendiente > 1
    int p = 2 * dx - dy;
    int x = x0;

    for (int y = y0; y != y1; y += stepY) {
      glVertex2i(x, y);
      if (p <= 0) {
        p += 2 * dx;
      } else {
        p += 2 * (dx - dy);
        x += stepX;
      }
    }
  }

  glVertex2i(x1, y1);
  glEnd();
}

void circle(Point& center, int radius){
  int x, y;

  x = 0;
  y = radius;
  float d = 1.0f - radius;

  glBegin(GL_POINTS);
  while(x <= y){
    glVertex2i(center.x + x, center.y + y);
    glVertex2i(center.x - x, center.y + y);
    glVertex2i(center.x + x, center.y - y);
    glVertex2i(center.x - x, center.y - y);
    glVertex2i(center.x + y, center.y + x);
    glVertex2i(center.x - y, center.y + x);
    glVertex2i(center.x + y, center.y - x);
    glVertex2i(center.x - y, center.y - x);
    if(d <= 0){
      d += 2 * x + 3;
    } else {
      d += 2*(x - y) + 5;
      y--;
    }
    x++;
  }
  glEnd();
}
