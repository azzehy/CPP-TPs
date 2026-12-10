#include "Vec2.h"

Vec2::Vec2(double x, double y): X(x), Y(y){}

Vec2& Vec2::operator+=(const Vec2& other){
  X += other.X;
  Y += other.Y;

  return *this;
}

Vec2 operator+(const Vec2& a, const Vec2& b){
  Vec2 result = a;
  result += b;
  return result;
}

std::ostream& operator<<(std::ostream& os, const Vec2& v){
  os << "(" << v.X << ", " << v.Y << ")";
  return os;
}