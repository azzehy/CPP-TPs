#pragma once

#include<iostream>
#include "CStack.h"

class CPile : public CStack
{
public:
	explicit CPile(int capacity = 10);
	~CPile();

	CStack& operator>(int& val) override;
};