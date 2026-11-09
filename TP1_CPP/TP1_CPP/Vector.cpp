#include "Vector.h"
#include <cstdio>
#include<iostream>
using namespace std;

Vector::Vector() : Size(0), Vec(nullptr)
{
	printf("Constructeur par defaut\n");
}

Vector::Vector(const double* v, unsigned int size) : Size(size), Vec(nullptr)
{
	printf("Cosntructeur avec argument\n");
	if (Size>0)
	{
		Vec = new double[Size];
		for (unsigned int i = 0; i < Size; i++)
		{
			Vec[i] = v[i];
		}
	}
}

Vector::Vector(const Vector& v) : Size(v.Size), Vec(nullptr)
{
	printf("Constructeur par recopie\n");
	if (Size > 0) {
		Vec = new double[Size];
		for (unsigned int i = 0; i < Size; i++)
		{
			Vec[i] = v.Vec[i]; //on copie les valeurs depuis v qui est l'argument
		}
	}
}

Vector::~Vector()
{
	printf("Destructeur\n");
	delete[] Vec;
}
