#pragma once

class A;

class B
{
public:
	B();
	B(const B& b);
	B(B&& b);
	~B();
	B& operator=(const B& b);
	B& operator=(B&& b);
	friend class A;

private:
	double x;
	double y;
};
