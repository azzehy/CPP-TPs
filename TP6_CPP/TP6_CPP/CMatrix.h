#pragma once
#include<iostream>
#include <iomanip>
#include<stdexcept>
#include <string>
#include <initializer_list>

template<typename T = int, int L = 3, int C = 3>
class CMatrix
{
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
	//TP6
	CMatrix(std::initializer_list<T> liste)
	{
		if (static_cast<int>(liste.size()) != L * C)
			throw std::invalid_argument("CMatrix : " + std::to_string(L * C)
				+ " valeurs attendues, " + std::to_string(liste.size()) + " recues");

		int k = 0;
		for (const T& valeur : liste)
		{
			Data[k / C][k % C] = valeur;   // ligne = k / C, colonne = k % C
			k++;
		}
	}


	CMatrix(const CMatrix& m) {
		for (int i = 0; i < L; i++)
			for (int j = 0; j < C; j++)
				Data[i][j] = m.Data[i][j];
	}
	// in CMatrix&& we use move and i dont feel like writing it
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

	//TP6
	template <typename F>
	void Apply(F op)
	{
		for (int i = 0; i < L; i++)
			for (int j = 0; j < C; j++)
				Data[i][j] = op(Data[i][j]);
	}
	// this comment is for me not you
	// we copy [d] in lambda so we can use it
	// and (T a) is the cell of the matrix that Apply give
	// Exemple : m = [ 6,  9]  puis  m -= 1  (donc d = 1)
	//               [12, 15]
	// and here Apply call lambda on each 
	//   -> m = [ 5,  8]
	//          [11, 14]
	CMatrix& operator+=(double d)
	{
		Apply(CAddition(d));
		// exactement equivalent a :
		// Apply([d](T a) { return static_cast<T>(a + d); });
		return *this;
	}

	// avec lambda
	CMatrix& operator-=(double d)
	{
		Apply([d](T a) { return static_cast<T>(a - d); });
		return *this;
	}

	CMatrix& operator*=(double d)
	{
		Apply([d](T a) { return static_cast<T>(a * d); });
		return *this;
	}

	CMatrix& operator/=(double d)
	{
		if (d == 0)
			throw std::invalid_argument("CMatrix : division par zero");
		Apply([d](T a) { return static_cast<T>(a / d); });
		return *this;
	}

private:
	//TP6
	// for this i had to ask Mme claudia and ai 2.Q4
	//same for Apply process just stocking d in D and calling op()
	class CAddition
	{
	public:
		explicit CAddition(double d) : D(d) {}

		T operator()(T a) const
		{
			return static_cast<T>(a + D);
		}

	private:
		double D;
	};

	T Data[L][C];
	void CheckIndex(int i, int j) const {
		if (i < 0 || i >= L || j < 0 || j >= C)
		{
			throw std::out_of_range("ligne ou colone n existe pas");
		}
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
