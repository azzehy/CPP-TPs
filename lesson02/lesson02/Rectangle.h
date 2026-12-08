#pragma once

class Rectangle
{
public:
	Rectangle(double width, double height);
	~Rectangle();
	double Area() const;//const: promises not to modify the object
	void Scale(double k);//modifies the object, so no const

private:
	double Width;
	double Height;
	

};
