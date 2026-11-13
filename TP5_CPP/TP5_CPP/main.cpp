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

int main()
{
	cout << "########## Partie 1 : listing 1 ##########" << endl;
	Listing1();

	

	return 0;
}