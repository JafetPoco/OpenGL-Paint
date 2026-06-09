#include "math.h"
#include <algorithm>
#include <cmath>
#include <iostream>

Point operator+(const Point &p1, const Point &p2){
  return {p1.x + p2.x, p1.y + p2.y};
}

Point operator-(const Point &p1, const Point &p2){
  return {p1.x - p2.x, p1.y - p2.y};
}

Point operator*(const Point &p1, int s){
  return {p1.x * s, p1.y * s};
}

Point operator*(const Point &p1, float s){
  return {
    static_cast<int>(std::round(p1.x * s)),
    static_cast<int>(std::round(p1.y * s))
  };
}

float dot(const Point &p1, const Point &p2){
  return p1.x * p2.x + p1.y * p2.y;
}

float length(const Point &p){
  return std::sqrt(dot(p, p));
}


float distanceToSegment(const Point &p, const Point &a, const Point &b){
  const Point ab = b - a;
  const float abLen2 = dot(ab, ab);
  if (abLen2 <= 0.0001f)
  {
    return length(p - a);
  }

  float t = dot(p - a, ab) / abLen2;
  t = std::clamp(t, 0.0f, 1.0f);
  const Point proj = a + ab * t;
  return length(p - proj);

}



Mat3 identity(){
  Mat3 m{};
  m.m[0][0] = 1.0f;
  m.m[1][1] = 1.0f;
  m.m[2][2] = 1.0f;
  return m;
}

Mat3 translate(const Point &p){
  Mat3 m = identity();
  m.m[0][2] = p.x;
  m.m[1][2] = p.y;
  return m;
}

Mat3 rotate(float angle){
  Mat3 m = identity();
  const float c = std::cos(angle);
  const float s = std::sin(angle);
  m.m[0][0] = c;
  m.m[0][1] = -s;
  m.m[1][0] = s;
  m.m[1][1] = c;
  return m;
}

Mat3 scale(float s){
  Mat3 m = identity();
  m.m[0][0] = s;
  m.m[1][1] = s;
  return m;
}

Mat3 operator*(const Mat3 &m1, const Mat3 &m2){
  Mat3 r{};
  for (int i = 0; i < 3; ++i){
    for (int j = 0; j < 3; ++j){
      float sum = 0.0f;
      for (int k = 0; k < 3; ++k){
        sum += m1.m[i][k] * m2.m[k][j];
      }
      r.m[i][j] = sum;
    }
  }
  return r;
}

Mat3 Transform::transformMatrix(){
  Mat3 m = translate(position);
  return m;
}

Point apply(const Mat3& m, const Point& p){
  return {
    static_cast<int>(m.m[0][0] * p.x + m.m[0][1] * p.y + m.m[0][2]),
    static_cast<int>(m.m[1][0] * p.x + m.m[1][1] * p.y + m.m[1][2])};
}
