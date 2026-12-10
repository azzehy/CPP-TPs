#pragma once
#include<iostream>

class Vec2
{
public:
    Vec2(double x = 0, double y = 0);
    Vec2& operator+=(const Vec2& other);
    friend std::ostream& operator<<(std::ostream& os, const Vec2& v);//friend to read private attributes
private:
    double X;
    double Y;
};

Vec2 operator+(const Vec2& a, const Vec2& b);