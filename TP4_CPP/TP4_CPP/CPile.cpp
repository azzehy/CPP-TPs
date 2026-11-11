#include "CPile.h"
#include<exception>

CPile::CPile(int capacity) : CStack(capacity)
{
}
CPile::~CPile() {
	std::cout << "destruction de cpile" << std::endl;
}

CStack& CPile::operator>(int& val)
{
	if (Count == 0) throw std::underflow_error("Pile vide");

	val = Tab[--Count]; // dernier element du table
	return(*this);
}