#include "A.h"
#include <iostream>

using namespace std;

A::A(): x(0.0), y(0.0)
{
	cout << "A::A() = Constructeur par defaut de la classe A" << endl;
}

A::A(const A& a)
{
	x = a.x;
	y = a.y;
	cout << "A::A(const A&) = Constructeur de recopie de la classe A" << endl;
}
A::A(A&& a)
{
	x = a.x;
	y = a.y;
	cout << "A::A(A&&) = Constructeur de deplacement de la classe A" << endl;
}

A::~A()
{
	cout << "A::~A() = Destructeur de la classe A" << endl;
}

A& A::operator=(const A& a)
{
	x = a.x;
	y = a.y;
	cout << "A::operator=(const A&) = Affectation par recopie de la classe A" << endl;
	return *this;
}

A& A::operator=(A&& a)
{
	x = a.x;
	y = a.y;
	cout << "A::operator=(A&&) = Affectation par deplacement de la classe A" << endl;
	return *this;
}


A::A(const B& other)
{
	x = other.x;
	y = other.y;
	cout << "A::A(const B&) = Construction d'un A a partir d'un B" << endl;
}
//
//A& A::operator=(const B& other)
//{
//	x = other.GetX();
//	y = other.GetY();
//	cout << "A::operator=(const B&) = Affectation d'un B a un A" << endl;
//	return *this;
//}