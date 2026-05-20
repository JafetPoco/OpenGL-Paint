#include "utils.h"
#include <cmath>

Point operator+(const Point &p1, const Point &p2){
  return {p1.x + p2.x, p1.y + p2.y};
}

Point operator-(const Point &p1, const Point &p2){
  return {p1.x - p2.x, p1.y - p2.y};
}

float dot(const Point &p1, const Point &p2){
  return p1.x * p2.x + p1.y * p2.y;
}

float length(Point &p){
  return std::sqrt(dot(p, p));
}
