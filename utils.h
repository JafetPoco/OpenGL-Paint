#ifndef UTILS_H
#define UTILS_H

struct Color{
  float r, g, b;

  Color(float r, float g, float b) : r(r), g(g), b(b) {}
  Color() : r(0.0f), g(0.0f), b(0.0f) {}

  static Color Red() {return Color(1.0f, 0.0f, 0.0f);}
  static Color Green() {return Color(0.0f, 1.0f, 0.0f);}
  static Color Blue() {return Color(0.0f, 0.0f, 1.0f);}
};

struct Point{
  int x, y;

  Point(int x, int y) : x(x), y(y) {}
};

#endif
