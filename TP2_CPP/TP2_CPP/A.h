#pragma once
#include "B.h"

class A
{
public:
	A();
	A(const A& a);
	A(A&& a);
	~A();
	A& operator=(const A & a);
	A& operator=(A&& a);

	A(const B& other);                 // construction depuis un B
	//A& operator=(const B& other);      // affectation depuis un B

private:
	double x;
	double y;
};
