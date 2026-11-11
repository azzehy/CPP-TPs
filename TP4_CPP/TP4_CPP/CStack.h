#pragma once
#include<iostream>

class CStack {
protected:
	int* Tab;
	int Capacity;
	int Count;
public:
	CStack(int capacity = 10);
	virtual ~CStack();


	CStack(const CStack& obj);
	CStack(CStack &&obj);

	int GetSize() const;
	int GetCapacity() const;
	
	
	CStack& operator<(int val); //identique pour empiler pile et file pas besoin redef
	virtual CStack& operator>(int& value) = 0;

	

	friend std::ostream& operator<<(std::ostream& os, const CStack& s); //pour affiche identique

};