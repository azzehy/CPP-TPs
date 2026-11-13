#pragma once
#include<iostream>
#include <iomanip>
#include<stdexcept>

template<typename T = int, int L = 3, int C = 3>
class CMatrix
{
private:
	T Data[L][C];
	void CheckIndex(int i, int j) const {
		if (i <0 || i>=L || j <0 || j >=C)
		{
			throw std::out_of_range("ligne ou colone n existe pas");
		}
	}
public:
	//forme canonique de capolien
	CMatrix() {
		for (int i = 0; i < L; i++)
		{
			for (int j = 0; j < C; j++)
			{
				Data[i][j] = T();
			}
		}
	}


	CMatrix(const CMatrix& m) {
		for (int i = 0; i < L; i++)
			for (int j = 0; j < C; j++)
				Data[i][j] = m.Data[i][j];
	}

	CMatrix& operator=(const CMatrix& m) {
		if (this != &m)
			for (int i = 0; i < L; i++)
				for (int j = 0; j < C; j++)
					Data[i][j] = m.Data[i][j];

		
		return(*this);
	}
	~CMatrix() {

	}

	// ici pour cm2 listing 2
	T& operator()(int i, int j) {
		CheckIndex(i, j);
		return Data[i][j];
	}

	// ici pour cm3 les const
	const T& operator()(int i, int j) const {
		CheckIndex(i, j);
		return Data[i][j];
	}

	CMatrix& operator+=(double d) {
		for (int i = 0; i < L; i++)
		{
			for (int j = 0; j < C; j++)
			{
				Data[i][j] = static_cast<T>(Data[i][j] + d);
			}
		}
		return *this;
	}

	CMatrix& operator-=(double d)
	{
		for (int i = 0; i < L; i++)
			for (int j = 0; j < C; j++)
				Data[i][j] = static_cast<T>(Data[i][j] - d);
		return *this;
	}

	CMatrix& operator*=(double d)
	{
		for (int i = 0; i < L; i++)
			for (int j = 0; j < C; j++)
				Data[i][j] = static_cast<T>(Data[i][j] * d);
		return *this;
	}

	CMatrix& operator/=(double d)
	{
		if (d == 0)
			throw std::invalid_argument("CMatrix : division par zero");
		for (int i = 0; i < L; i++)
			for (int j = 0; j < C; j++)
				Data[i][j] = static_cast<T>(Data[i][j] / d);
		return *this;
	}

};


template <typename T, int L, int C>
std::ostream& operator<<(std::ostream& os, const CMatrix<T, L, C>& m)
{
	for (int i = 0; i < L; i++)
	{
		if (i > 0) os << std::endl;
		os << "[";
		for (int j = 0; j < C; j++)
		{
			if (j > 0) os << ",";
			os << std::setw(3) << m(i, j);
		}
		os << "]";
	}
	return os;
}
