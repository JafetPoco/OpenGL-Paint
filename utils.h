#ifndef UTILS_H
#define UTILS_H

#include <deque>
enum class SubMode{
  None,
  Color,
};

enum class Mode{
  View,
  Line,
  Circle,
  Rect,
  Polygon,
  Select
};

struct Color{
  float r, g, b;

  Color(float r, float g, float b) : r(r), g(g), b(b) {}
  Color() : r(1.0f), g(1.0f), b(1.0f) {}

  static Color Red() {return Color(1.0f, 0.0f, 0.0f);}
  static Color Green() {return Color(0.0f, 1.0f, 0.0f);}
  static Color Blue() {return Color(0.0f, 0.0f, 1.0f);}
  static Color White() {return Color(1.0f, 1.0f, 1.0f);}
};

struct Point{
  int x, y;

  Point(int x, int y) : x(x), y(y) {}
};

Point operator+(const Point &p1, const Point &p2);
Point operator-(const Point &p1, const Point &p2);
Point operator*(const Point &p1, int s);
Point operator*(const Point &p1, float s);
float dot(const Point &p1, const Point &p2);
float length(const Point &p);

float distanceToSegment(const Point &p, const Point &a, const Point &b);

#endif
