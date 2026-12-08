#include "Scores.h"
#include<iostream>

using namespace std;

int Scores::Count = 0;

Scores::Scores() : Values(nullptr), Size(0) {
	cout << "+ Scores" << endl;
	Count++;
}

Scores::~Scores() {
	cout << "- Scores" << endl;
	delete[] Values;
	Count--;
}

void Scores::Add(double value) {
	double* newArray = new double[Size + 1];
	for (int i = 0; i < Size; i++) {
		newArray[i] = Values[i];
	}
	newArray[Size] = value;

	delete[] Values;

	Values = newArray;
	Size++;
}

int Scores::GetSize() const { return Size; }

double Scores::Get(int index) const { return Values[index]; }

double Scores::Average() const{
	double sum = 0;
	if (Size == 0) return 0;
	for (int i = 0; i < Size; i++)
	{
		sum += Values[i];
	}
	return sum / Size;
}
int Scores::GetCount() { return Count; }
