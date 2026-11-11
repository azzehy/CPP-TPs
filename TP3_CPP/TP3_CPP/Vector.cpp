#include "Vector.h"
#include <cstdlib>
#include <iostream>
#include <cmath>
#include <stdexcept>
#include "VectorException.h"
using namespace std;

Vector::Vector() : Vec(nullptr), Size(0)
{
	cout << "Vector::Vector()" << endl;
}

Vector::Vector(const Vector& v)
{
	cout << "Vector::Vector(const Vector &v)" << endl;

	Size = v.Size;
	Vec = (double*)malloc(Size * sizeof(double));
	for (unsigned int i = 0; i < v.Size; ++i) Vec[i] = v.Vec[i];
}

Vector::Vector(Vector&& v) : Vec(v.Vec), Size(v.Size)
{
	cout << "Vector::Vector(Vector&& v)" << endl;

	v.Vec = nullptr;
	v.Size = 0;
}

Vector::Vector(const double* tab, unsigned int size)
{
	cout << "Vector::Vector(const double* tab, unsigned int size)" << endl;

	Size = size;
	Vec = (double*)malloc(size * sizeof(double));
	for (unsigned int i = 0; i < size; ++i) Vec[i] = tab[i];
}

Vector::~Vector()
{
	cout << "Vector::~Vector()" << endl;

	free(Vec);
}

Vector& Vector::operator=(const Vector& v)
{
	cout << "Vector& Vector::operator=(const Vector& v)" << endl;

	Size = v.Size;
	free(Vec);
	Vec = (double*)malloc(Size * sizeof(double));
	for (unsigned int i = 0; i < v.Size; ++i) Vec[i] = v.Vec[i];

	return(*this);
}

Vector& Vector::operator=(Vector&& v)
{
	cout << "Vector& Vector::operator=(Vector&& v)" << endl;

	free(Vec);
	Vec = v.Vec;
	Size = v.Size;
	v.Vec = nullptr;
	v.Size = 0;

	return(*this);
}

void Vector::AddData(double d)
{
	Size++;
	Vec = (double*)realloc(Vec, Size * sizeof(double));
	Vec[Size - 1] = d;
}

void Vector::AddVector(const double* v, unsigned int size)
{
	Vec = (double*)realloc(Vec, (Size + size) * sizeof(double));
	for (unsigned int i = 0; i < size; ++i) Vec[Size + i] = v[i];
	Size += size;
}

void Vector::ReplaceVector(const double* v, unsigned int size)
{
	Size = size;
	free(Vec);
	Vec = (double*)malloc(Size * sizeof(double));
	for (unsigned int i = 0; i < size; ++i) Vec[i] = v[i];
}

void Vector::Reserve(unsigned int size)
{
	Size = size;
	Vec = (double*)realloc(Vec, Size * sizeof(double));
}

void Vector::Homothecy(double h)
{
	for (unsigned int i = 0; i < Size; ++i) Vec[i] *= h;
}

double Vector::Norm()
{
	double norm = 0;

	for (unsigned int i = 0; i < Size; ++i) norm += Vec[i] * Vec[i];
	norm = sqrt(norm);

	return norm;
}

double Vector::EuclideanDistance(const Vector& v1, const Vector& v2)
{
	if (v1.Size != v2.Size) {
		throw VectorException(
			VectorException::DimensionMismatch,
			"Distance euclidienne impossible : dimensions differentes"
		);
	}

	double dist = 0;

	for (unsigned int i = 0; i < v1.Size; ++i) dist += (v2.Vec[i] - v1.Vec[i]) * (v2.Vec[i] - v1.Vec[i]);
	dist = std::sqrt(dist);

	return dist;
}

// TP3-----------------------------------------------------------------

Vector& Vector::operator+=(const Vector& v) {
	if (Size != v.Size) {
		throw VectorException(
			VectorException::DimensionMismatch,
			"Addition impossible : dimensions differentes"
		);
	}
	for (unsigned int i = 0; i < Size; i++)
	{
		Vec[i] += v.Vec[i];
	}
	return(*this);
}

Vector& Vector::operator-=(const Vector& v) {
	if (Size != v.Size) {
		throw VectorException(
			VectorException::DimensionMismatch,
			"Soustraction impossible : dimensions differentes"
		);
	}
	for (unsigned int i = 0; i < Size; i++)
	{
		Vec[i] -= v.Vec[i];
	}
	return(*this);
}

Vector& Vector::operator*=(double d) {
	Homothecy(d);
	return(*this);
}

Vector Vector::operator-() const {
	Vector res(*this);
	for (unsigned int i = 0; i < res.Size; i++)
	{
		res.Vec[i] = -res.Vec[i];
	}
	return res;
}

Vector Vector::operator/(double d) const {
	if (d == 0.0) {
		throw VectorException(
			VectorException::DivisionByZero,
			"Division d'un vecteur par zero impossible"
		);
	}
	Vector res(*this);
	for (unsigned int i = 0; i < res.Size; i++)
	{
		res.Vec[i] /= d;
	}
	return res;
}

Vector operator+(Vector v1, const Vector& v2) {
	v1 += v2;
	return v1;
}

Vector operator-(Vector v1, const Vector& v2) {
	v1 -= v2;
	return v1;
}

double operator*(const Vector& v1, const Vector& v2) {
	if (v1.GetSize() != v2.GetSize()) {
		throw VectorException(
			VectorException::DimensionMismatch,
			"Produit scalaire impossible : dimensions differentes"
		);
	}
	double res = 0.0;
	for (unsigned int i = 0; i < v1.GetSize(); i++)
	{
		res += v1[i] * v2[i];
	}
	return res;
}

bool operator==(const Vector& v1, const Vector& v2) {
	if (v1.GetSize() != v2.GetSize()) {
		return false;
	}
	for (unsigned int i = 0; i < v1.GetSize(); i++)
	{
		if (v1[i] != v2[i])
		{
			return false;
		}
	}
	return true;
}

bool operator!=(const Vector& v1, const Vector& v2) {
	return !(v1 == v2);
}

// 2eme partie TP3
std::ostream& operator<<(std::ostream& os, const Vector& v)
{
	os << '[';
	for (unsigned int i = 0; i < v.GetSize(); ++i)
	{
		if (i > 0) os << ", ";
		os << v[i];
	}
	return os << ']';
}
std::istream& operator>>(std::istream& is, Vector& v)
{
	int size = 0;
	if (!(is >> size)) return is;
	if (size < 0)
	{
		is.setstate(std::ios::failbit);
		return is;
	}

	
	// We fill the temporary vec if reading fails in the middle
	Vector tmp;
	tmp.Reserve(static_cast<unsigned int>(size));
	for (unsigned int i = 0; i < tmp.GetSize(); ++i)
		if (!(is >> tmp[i])) return is;

	v = std::move(tmp);
	return is;
}