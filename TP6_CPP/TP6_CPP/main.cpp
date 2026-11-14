#include <iostream>
#include "Produits.h"

using namespace std;

int main()
{
	CMatrix<int, 2, 3> A = { 1, 2, 3,
							 4, 5, 6 };

	CMatrix<double, 3, 2> B = { 0.5, 1,
								1.5, 2,
								2.5, 3 };

	cout << "A (2x3, int) :" << endl << A << endl;
	cout << "B (3x2, double) :" << endl << B << endl;

	cout << endl << "A * B (2x2, double) :" << endl << A * B << endl;
	cout << endl << "B * A (3x3, double) :" << endl << B * A << endl;

	CMatrix<int, 2, 2> I = { 1, 0,
							 0, 1 };   // matrice identite
	cout << endl << "I * (A * B) = A * B :" << endl << I * (A * B) << endl;

	// just wanted to see decltype in action it wont compile
	// cout << A * A << endl;

	CMatrix<int, 3, 1> u = { 1, 2, 3 };
	CMatrix<double, 3, 1> w = { 0.5, 0.5, 0.5 };
	cout << endl << "Produit scalaire u . w = " << ProduitScalaire(u, w) << endl;

	return 0;
}
