// lesson01.cpp : Defines the entry point for the application.
//

#include "lesson01.h"

using namespace std;

int SumOfSquares(int n) {
	int sum = 0;
	for (int i = 1; i <= n; i++)
	{
		sum += i * i;
	}
	return sum;
}

void Swap(int& a, int& b) {
	int temp = a;
	a = b;
	b = temp;
}

double Max(const double tab[], int size) {
	double largest = tab[0];
	for (int i = 0; i < size; i++)
	{
		if (tab[i] >= largest) largest = tab[i];
	}
	return largest;
}

int main()
{
	//// question 1
	int n;
	cout << "enter a number: ";
	cin >> n;
	cout << SumOfSquares(n) << endl;

	// question 2
	int vOne = 5, vTwo = 3;
	cout << "value of number 1 is: " << vOne << " and for the second: " << vTwo << endl;
	Swap(vOne, vTwo);
	cout << "value of number 1 is: " << vOne << " and for the second: " << vTwo << endl;
	// if we remove the & the function only works on a cipy of the varaible not the ones 
	// in the memory and the get swaped in the function but they get erased in the end of the function


	// question 3
	double t[3] = { -5, -2, -9 };
	cout << "largest number in the table is: " << Max(t, 3) << endl;


	return 0;
}
