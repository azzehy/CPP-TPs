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

/* this is what i got 
A (2x3, int) :
[  1,  2,  3]
[  4,  5,  6]
B (3x2, double) :
[0.5,  1]
[1.5,  2]
[2.5,  3]

A * B (2x2, double) :
[ 11, 14]
[24.5, 32]

B * A (3x3, double) :
[4.5,  6,7.5]
[9.5, 13,16.5]
[14.5, 20,25.5]

I * (A * B) = A * B :
[ 11, 14]
[24.5, 32]

Produit scalaire u . w = 3
*/