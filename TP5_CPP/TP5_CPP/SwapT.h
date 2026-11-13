#include <iostream>

//parti 1
//void SwapT(int& a, int& b)
//{
//	int temp = a;
//	a = b;
//	b = temp;
//}

template <typename T>
void SwapT(T& x, T& y)
{
	T temp = x;
	x = y;
	y = temp;
}
