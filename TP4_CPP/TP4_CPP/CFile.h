#pragma once
#include"CStack.h"

class CFile : public CStack
{
public:
	
	explicit CFile(int capacity = 10);
	~CFile();

	CStack& operator>(int& value) override;
};