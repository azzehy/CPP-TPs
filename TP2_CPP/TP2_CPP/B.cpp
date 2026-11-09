#include "B.h"
#include <iostream>

using namespace std;

B::B() : x(0.0), y(0.0)
{
	cout << "B::B() = Constructeur par defaut de la classe B" << endl;
}

B::B(const B& b)
{
	x = b.x;
	y = b.y;
	cout << "B::B(const B&) = Constructeur de recopie de la classe B" << endl;
}
B::B(B&& b)
{
	x = b.x;
	y = b.y;
	cout << "B::B(B&&) = Constructeur de deplacement de la classe B" << endl;
}

B::~B()
{
	cout << "B::~B() = Destructeur de la classe B" << endl;
}

B& B::operator=(const B& b)
{
	x = b.x;
	y = b.y;
	cout << "B::operator=(const B&) = Bffectation par recopie de la classe B" << endl;
	return *this;
}

B& B::operator=(B&& b)
{
	x = b.x;
	y = b.y;
	cout << "B::operator=(B&&) = Bffectation par deplacement de la classe B" << endl;
	return *this;
}