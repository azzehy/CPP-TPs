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

// TP2---------------------------------------------------------------
//***************Q1****************
Vector::Vector(Vector&& v) : Size(v.Size), Vec(v.Vec)
{
	printf("Vector::Vector(Vector&&) [deplacement]\n");
	v.Size = 0;
	v.Vec = nullptr;
}

//***************Q2****************

Vector& Vector::operator=(const Vector& v)
{
	cout << "Vector::operator=(const Vector&) [recopie]" << endl;
	// eviter auto affectation
	if (this != &v) {
		delete[] Vec;
		Size = v.Size;
		Vec = nullptr;
		if (Size > 0) {
			Vec = new double[Size];
			for (unsigned int i = 0; i < Size; i++)
			{
				Vec[i] = v.Vec[i];
			}
		}
	}
	return *this;
}

Vector& Vector::operator=(Vector&& v)
{
	cout << "Vector::operator=(Vector&&) [deplacement]" << endl;

	if (this != &v) {
		delete[] Vec;
		Size = v.Size;
		Vec = v.Vec;

		v.Size = 0;
		v.Vec = nullptr;
	}
	return *this;
}

//***********************Q3***************
void Vector::Reserve(unsigned int size)
{
	cout << "Vector::Reserve(" << size << ")" << endl;
	// on doit verifier que c'est pas le meme taille
	if (size == Size) return;
	double* newVec = nullptr;
	if (size>0)
	{
		newVec = new double[size];
		//pour rien chnager on prend le plus petit sinon in doit remplier les caes vide
		unsigned int n = size < Size ? size : Size;

		for (unsigned int i = 0; i < n; i++)
		{
			newVec[i] = Vec[i];
		}
	}

	delete[] Vec;
	Vec = newVec;
	Size = size;
}

//---------------------------------------------------------------------------------
unsigned int Vector::GetSize() const
{
	//printf("on a utilise le GetSize\n");
	return Size;
}

const double* Vector::GetVector() const
{
	printf("on a utilise le GetVector\n");
	return Vec;
}

void Vector::AddVector(const double* v, unsigned int size)
{
	printf("Ajout de vector\n");
	if (size == 0)
	{
		return;
	}

	double* newVec = new double[Size + size];

	for (unsigned int i = 0; i < Size; i++)
	{
		newVec[i] = Vec[i];
	}

	for (unsigned int i = 0; i < size; i++)
	{
		newVec[Size + i] = v[i];
	}

	delete[] Vec;
	Vec = newVec;
	Size = Size + size;
}

void Vector::AddData(double v)
{
	printf("Ajout Data simple\n");
	AddVector(&v, 1);
}

void Vector::ReplaceVector(const double* v, unsigned int size)
{
	printf("replaces de vecteur tot\n");

	double* newVec = nullptr;

	if (size > 0)
	{
		newVec = new double[size];
		for (unsigned int i = 0; i < size; i++)
		{
			newVec[i] = v[i];
		}
	}

	delete[] Vec;
	Vec = newVec;
	Size = size;
}