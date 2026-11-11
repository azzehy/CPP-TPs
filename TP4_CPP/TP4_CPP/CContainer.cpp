#include "CContainer.h"
#include<stdexcept>

CContainer::CContainer(int size) : Tab(nullptr) ,Size(size)
{
	if (size <= 0) {
		throw std::invalid_argument("taille doit etre positif");
	}

	Tab = new CStack *[Size];
	for (int i = 0; i < size; i++)
	{
		Tab[i] = nullptr;
	}
}

CContainer::~CContainer() {
	delete[] Tab;
}


CStack*& CContainer::operator[](int i)
{
	if (i >= Size || i < 0) throw std::out_of_range("out of range");
	return Tab[i];
}

CStack* CContainer::operator[](int i) const {
	if (i >= Size || i < 0) throw std::out_of_range("out of range");
	return Tab[i];
}