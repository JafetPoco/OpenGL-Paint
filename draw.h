#ifndef DRAW_H
#define DRAW_H

#include "shapes.h"

void DrawLine(Shape lineShape);
void DrawCircle(Shape circleShape);
void DrawRect(Shape rectShape);
void DrawPoly(Shape polyShape);
void drawShapeOutline(const Shape &s);
void drawHighlight(const Shape &s, const Color &c);
void drawFillShape(const Shape &s);

#endif

