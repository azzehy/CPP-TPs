#include "CStack.h"
#include<stdexcept>

CStack::CStack(int capacity) : Tab(nullptr) ,Capacity(capacity), Count(0) {
	// on peut verifie avant
	if (capacity <= 0)
	{
		throw std::invalid_argument("size need to be positive");
	}
	Tab = new int[capacity];
}

CStack::~CStack() {
	delete[] Tab;
	std::cout << "destruction de cstack" << std::endl;
}

CStack::CStack(const CStack& obj) {
	std::cout << "par recopie" << std::endl;
	Capacity = obj.Capacity;
	Count = obj.Count;
	Tab = new int[Count];
	//ou d'apres madame claudia
	//std:memcpy(Tab, obj.Tab, Count * sizeof(int));
	for (int i = 0; i < obj.Count; i++)	
	{
		Tab[i] = obj.Tab[i];
	}

}

CStack::CStack(CStack&& obj): 
	Tab(obj.Tab), Capacity(obj.Capacity), Count(obj.Count){
	obj.Tab = nullptr;
	obj.Capacity = 0;
	obj.Count = 0;
}

int CStack::GetSize() const {
	return Count;
}

int CStack::GetCapacity() const {
	return Capacity;
}

CStack& CStack::operator<(int value) {
	if (Count == Capacity) {
		throw std::overflow_error("already full");
	}
	Tab[Count] = value;
	Count++;
	return(*this);
}

std::ostream& operator<<(std::ostream& os, const CStack& s) {
	os << "[";
	for (int i = 0; i < s.Count; i++)
	{
		if (i > 0) os << " ";
		os << s.Tab[i];
	}
	os << "]";
	return os;

}
//CStack& CStack::operator=(CStack&& obj) {
//	ArrSize = std::move(obj.ArrSize);
//	CurrentSize = std::move(obj.CurrentSize);
//	delete[] Array;
//	Array = obj.Array;
//	obj.Array = nullptr;
//
//	return(*this);
//}