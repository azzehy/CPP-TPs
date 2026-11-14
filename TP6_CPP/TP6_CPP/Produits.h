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

