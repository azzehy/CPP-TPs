#include "Rectangle.h"
#include<iostream>
using namespace std;

Rectangle::Rectangle(double width, double height) : Width(width), Height(height) {
	cout << "+ Rectangle" << std::endl;
}

Rectangle::~Rectangle(){ std::cout << "- Rectangle" << std::endl; }

double Rectangle::Area() const { return Width * Height; }

void Rectangle::Scale(double k) { Width *= k; Height *= k; }
