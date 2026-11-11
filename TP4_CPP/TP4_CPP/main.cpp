#include <iostream>
#include <stdexcept>
#include "CStack.h"
#include "CPile.h"
#include "CFile.h"
#include "CContainer.h"

using namespace std;

// ---------------------------------------------------------------
// Listing 1 : operateurs < et >
// ---------------------------------------------------------------
void Listing1()
{
	cout << "===== Listing 1 =====" << endl;

	CFile fifo;
	CPile lifo;
	int i;

	fifo < 0 < 1;
	fifo > i;
	cout << "file (" << fifo.GetSize() << ") : " << i << endl;

	lifo < 0 < 1;
	lifo > i;
	cout << "pile (" << lifo.GetSize() << ") : " << i << endl;
}

// ---------------------------------------------------------------
// Listing 2 : liaison dynamique
// ---------------------------------------------------------------
void Listing2()
{
	cout << endl << "===== Listing 2 =====" << endl;

	CStack* ptStack;
	CFile fifo;
	CPile lifo;
	int i;

	ptStack = &fifo;
	*ptStack < 0 < 1;
	cout << "pile = " << *ptStack << endl;
	*ptStack > i;
	cout << "pile = " << *ptStack << " i = " << i << endl;

	ptStack = &lifo;
	*ptStack < 0 < 1;
	cout << "pile = " << *ptStack << endl;
	*ptStack > i;
	cout << "pile = " << *ptStack << " i = " << i << endl;
}

// ---------------------------------------------------------------
// Listing 3 : transtypage
// ---------------------------------------------------------------
void Listing3()
{
	cout << endl << "===== Listing 3 =====" << endl;

	CContainer v(2);
	CPile pile, * pPile;
	CFile file, * pFile;

	v[0] = &pile;
	v[1] = &file;

	// pFile = v[0];//on aura error de compil

	// Solution propser dynamic_cast verifie le VRAI type de lobjet a l execution
	pFile = dynamic_cast<CFile*>(v[0]);   // v[0] est une CPile -> nullptr
	pPile = dynamic_cast<CPile*>(v[1]);   // v[1] est une CFile -> nullptr

	if (pFile != nullptr) cout << "v[0] est une CFile" << endl;
	else                  cout << "v[0] n'est pas une CFile : pFile = nullptr" << endl;

	if (pPile != nullptr) cout << "v[1] est une CPile" << endl;
	else                  cout << "v[1] n'est pas une CPile : pPile = nullptr" << endl;

	// Avec les bons indices la conversion reussit
	pPile = dynamic_cast<CPile*>(v[0]);
	pFile = dynamic_cast<CFile*>(v[1]);
	if (pPile != nullptr && pFile != nullptr)
		cout << "v[0] est bien une CPile et v[1] est bien une CFile" << endl;
}


int main()
{
	Listing1();
	Listing2();
	Listing3();
	return 0;
}
