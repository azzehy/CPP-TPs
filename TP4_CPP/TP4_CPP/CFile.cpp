#include"CFile.h"
#include<stdexcept>

CFile::CFile(int capacity) : CStack(capacity)
{
}

CFile::~CFile() {
	std::cout << "destruction de cfile" << std::endl;
}

CStack& CFile::operator>(int& value) {
	if (Count == 0) throw std::underflow_error("file vide");
	
	//premier element
	//value = Tab[0];

	//for (int i = 1; i < Count; i++)
	//{
	//	Tab[i - 1] = Tab[i];
	//}
	//Count--;

	//avec tableau circulaire
	value = Tab[bottom];
	bottom = (bottom + 1) % Capacity;
	--Count;
	return(*this);

}