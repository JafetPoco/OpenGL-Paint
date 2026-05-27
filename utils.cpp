#include "utils.h"
#include <algorithm>
#include <cmath>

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
