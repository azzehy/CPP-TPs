#pragma once
#include "CMatrix.h"

// wrote the first code without caring about type and changed it to be auto
template <typename T1, typename T2, int N>
auto ProduitScalaire(const CMatrix<T1, N, 1>& a, const CMatrix<T2, N, 1>& b)
-> decltype(a(0, 0)* b(0, 0))
{
	using TResultat = decltype(a(0, 0)* b(0, 0));

	TResultat resultat = TResultat();
	for (int i = 0; i < N; i++)
		resultat += a(i, 0) * b(i, 0);
	return resultat;
}


template <typename T1, typename T2, int L, int N, int C>
auto operator*(const CMatrix<T1, L, N>& a, const CMatrix<T2, N, C>& b)
-> CMatrix<decltype(a(0, 0)* b(0, 0)), L, C>
{
	using TResultat = decltype(a(0, 0)* b(0, 0));

	CMatrix<TResultat, L, C> resultat;
	for (int i = 0; i < L; i++)
		for (int j = 0; j < C; j++)
			for (int k = 0; k < N; k++)
				resultat(i, j) += a(i, k) * b(k, j);
	return resultat;
}