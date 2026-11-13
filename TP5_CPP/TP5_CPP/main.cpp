#include <iostream>
#include <string>
#include <stdexcept>
#include "SwapT.h"
#include "CMatrix.h"

using namespace std;

// ---------------------------------------------------------------
// Partie 1 : listing 1 (template de fonction)
// ---------------------------------------------------------------
void Listing1()
{
	int i = 5; int j = 6;
	cout << "i=" << i << " ; j=" << j << endl;
	SwapT<int>(i, j);          // type donne explicitement
	cout << "i=" << i << " ; j=" << j << endl;

	double f = 5.55, g = 6.66;
	cout << "f=" << f << " ; g=" << g << endl;
	SwapT<double>(f, g);
	cout << "f=" << f << " ; g=" << g << endl;

	std::string s = "chaine 1", t = "chaine 2";
	cout << "s=" << s << " ; t=" << t << endl;
	SwapT(s, t);               // type DEDUIT par le compilateur : std::string
	cout << "s=" << s << " ; t=" << t << endl;
}

// ---------------------------------------------------------------
// Partie 2 : listings 2 et 4.
// "CMatrix" devient "CMatrix<>" : c'est maintenant un template,
// les <> vides veulent dire "valeurs par defaut" (int, 3, 3).
// ---------------------------------------------------------------
void Listing2()
{
	cout << "=== 1 ===" << endl;
	CMatrix<> cm1;

	cout << "=== 2 ===" << endl;
	CMatrix<> cm2;

	cout << "=== Affectation par recopie ===" << endl;
	cm2 = cm1;

	cout << "=== Affectation foncteur lvalue ===" << endl;
	cm2(1, 2) = 3;

	cout << "=== Affectation foncteur rvalue ===" << endl;
	int x = cm2(1, 2);

	cout << "=== Affectation foncteur rvalue constante ===" << endl;
	const CMatrix<> cm3;
	int y = cm3(1, 2);

	cout << "x = " << x << " ; y = " << y << endl;
}

void Listing4()
{
	CMatrix<> m;

	cout << m(1, 2) << endl;
	m(1, 2) = 3;
	cout << m(1, 2) << endl;

	cout << m << endl;

	const CMatrix<>& r = m;
	cout << m(1, 2) << endl;
	cout << r << endl;
}

// ---------------------------------------------------------------
// Partie 2.2 : la meme classe avec d'autres types et d'autres tailles
// ---------------------------------------------------------------
void TestGenericite()
{
	CMatrix<double, 2, 4> md;     // 2 lignes, 4 colonnes de double
	md(0, 1) = 1.5;
	md += 2;
	cout << "CMatrix<double, 2, 4> :" << endl << md << endl;

	CMatrix<string, 2, 2> ms;     // 2x2 de chaines (les "zeros" sont des chaines vides)
	ms(0, 0) = "a";
	ms(1, 1) = "b";
	cout << "CMatrix<string, 2, 2> :" << endl << ms << endl;

	CMatrix<> a, b;               // SwapT (partie 1) fonctionne aussi sur nos matrices
	a(0, 0) = 1;
	b(0, 0) = 2;
	SwapT(a, b);
	cout << "apres SwapT(a, b) : a(0, 0) = " << a(0, 0) << " ; b(0, 0) = " << b(0, 0) << endl;
}

void TestErreurs()
{
	CMatrix<> m;

	try
	{
		m(1, 3) = 5;   // la colonne 3 n'existe pas (indices 0, 1, 2)
	}
	catch (const exception& e)
	{
		cout << "Erreur : " << e.what() << endl;
	}

	try
	{
		m /= 0;
	}
	catch (const exception& e)
	{
		cout << "Erreur : " << e.what() << endl;
	}
}

int main()
{
	cout << "########## Partie 1 : listing 1 ##########" << endl;
	Listing1();

	cout << endl << "########## Partie 2 : listing 2 ##########" << endl;
	Listing2();

	cout << endl << "########## Partie 2 : listing 4 ##########" << endl;
	Listing4();

	cout << endl << "########## Partie 2.2 : genericite ##########" << endl;
	TestGenericite();

	cout << endl << "########## Erreurs ##########" << endl;
	TestErreurs();

	return 0;
}