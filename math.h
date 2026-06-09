#ifndef MATH_H
#define MATH_H

struct Point{
  int x, y;

  Point(int x, int y) : x(x), y(y) {}
};

struct Mat3{
  float m[3][3];
};

struct Transform{
  Point position;
  float rotation;
  float scaleV;

  Transform() : position(0, 0), rotation(0.0f), scaleV(1.0f) {} 
  Mat3 transformMatrix();
};

Point operator+(const Point &p1, const Point &p2);
Point operator-(const Point &p1, const Point &p2);
Point operator*(const Point &p1, int s);
Point operator*(const Point &p1, float s);
float dot(const Point &p1, const Point &p2);
float length(const Point &p);
float distanceToSegment(const Point &p, const Point &a, const Point &b);

Mat3 identity();
Mat3 translate(const Point &p);
Mat3 rorate(float angle);
Mat3 scale(float s);

Mat3 operator*(const Mat3 &m1, const Mat3 &m2);
Point apply(const Mat3& m, const Point& p);

#endif
