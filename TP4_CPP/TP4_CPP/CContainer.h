#pragma once

#include "CStack.h"

class CContainer
{
	private:
		CStack** Tab;
		int Size;
	public:
		explicit CContainer(int size);
		~CContainer();

		int GetSize() const { return Size; }
		
		// l-value
		CStack*& operator[](int i);

		//r-vlaue
		CStack* operator[](int i) const;

};