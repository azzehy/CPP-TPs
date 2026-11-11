#include <cstdarg>
#include <iostream>
#include <limits>
#include "Vector.h"
#include"VectorException.h"


// j ai ecrit les test avec l assistant AI
Vector CreateVector(unsigned int nb, ...)
{
	va_list marker;
	Vector v;
	v.Reserve(nb);
	va_start(marker, nb);
	for (unsigned int i = 0; i < nb; ++i)
		v[i] = va_arg(marker, double);
	va_end(marker);
	return(v);
}

static void PrintError(const VectorException& e)
{
	std::cout << "  -> VectorException [" 
		<< VectorException::CodeToString(e.GetCode())
		<< "] : " << e.what() << std::endl;
}

// ---------------------------------------------------------------------------
// Partie 1 : opérateurs mathématiques
// ---------------------------------------------------------------------------
static void TestOperators()
{
	std::cout << "===== 1. Operateurs mathematiques =====" << std::endl;

	Vector v1 = CreateVector(3, 4.1, 1.0, 2.0);
	Vector v2 = CreateVector(2, 4.1, 1.0);
	Vector v3 = CreateVector(2, 2.0, 5.3);

	std::cout << "v1      = " << v1 << std::endl;
	std::cout << "v2      = " << v2 << std::endl;
	std::cout << "v1 == v2 : " << std::boolalpha
		<< (v1 == v2) << std::endl;

	std::cout << "v2 + v3 = " << (v2 + v3) << std::endl;
	std::cout << "v2 - v3 = " << (v2 - v3) << std::endl;
	std::cout << "-v2     = " << -v2 << std::endl;
	std::cout << "v2 / 2  = " << (v2 / 2.0) << std::endl;
	std::cout << "v2 * v3 = " << (v2 * v3) << std::endl;

	Vector v4 = v2;
	v4 *= 3.0;
	std::cout << "v2 * 3  = " << v4 << std::endl;

	std::cout << "v2 == copie de v2 : " << (v2 == Vector(v2)) << std::endl;
	std::cout << "v2 != v3          : " << (v2 != v3) << std::endl;

	std::cout << std::noboolalpha << std::endl;
}

// ---------------------------------------------------------------------------
// Partie 2 : flux (listing 2 du sujet)
// ---------------------------------------------------------------------------
static void TestStreams()
{
	std::cout << "===== 2. Flux d'entree/sortie =====" << std::endl;

	Vector v1 = CreateVector(4, 1.0, 2.0, 3.0, 4.0);
	Vector v2;

	std::cout << "Valeur de v1 : " << v1 << std::endl;
	std::cout << "Saisissez v2 (taille puis valeurs, ex : 3 1.5 2 7) : ";

	if (std::cin >> v2)
	{
		std::cout << "Valeur de v2 : " << v2 << std::endl;
	}
	else
	{
		std::cout << "Saisie invalide, v2 n'a pas ete modifie."
			<< std::endl;

		std::cin.clear();
		std::cin.ignore(
			std::numeric_limits<std::streamsize>::max(), '\n');
	}

	std::cout << std::endl;
}

// ---------------------------------------------------------------------------
// Partie 3 : exceptions
// ---------------------------------------------------------------------------
static void TestExceptions()
{
	std::cout << "===== 3. Exceptions =====" << std::endl;

	Vector a = CreateVector(3, 1.0, 2.0, 3.0);
	Vector b = CreateVector(2, 1.0, 2.0);

	std::cout << "a + b :" << std::endl;
	try
	{
		std::cout << (a + b) << std::endl;
	}
	catch (const VectorException& e)
	{
		PrintError(e);
	}

	std::cout << "a * b (produit scalaire) :" << std::endl;
	try
	{
		std::cout << (a * b) << std::endl;
	}
	catch (const VectorException& e)
	{
		PrintError(e);
	}

	std::cout << "EuclideanDistance(a, b) :" << std::endl;
	try
	{
		std::cout << Vector::EuclideanDistance(a, b) << std::endl;
	}
	catch (const VectorException& e)
	{
		PrintError(e);
	}

	std::cout << "a / 0 :" << std::endl;
	try
	{
		std::cout << (a / 0.0) << std::endl;
	}
	catch (const VectorException& e)
	{
		PrintError(e);
	}

	std::cout << "a -= b :" << std::endl;
	try
	{
		a -= b;
	}
	catch (const VectorException& e)
	{
		PrintError(e);
		std::cout << "a reste inchange : " << a << std::endl;
	}

	std::cout << "Capture generique avec std::exception :" << std::endl;
	try
	{
		std::cout << (a / 0.0) << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << "  -> std::exception : "
			<< e.what() << std::endl;
	}

	std::cout << std::endl;
}


int main()
{
	try
	{
		TestOperators();
		TestStreams();
		TestExceptions();
	}
	catch (const VectorException& e)
	{
		std::cerr << "VectorException non geree ["
			<< VectorException::CodeToString(e.GetCode())
			<< "] : " << e.what() << std::endl;
		return 1;
	}
	catch (const std::exception& e)
	{
		std::cerr << "Exception standard non geree : "
			<< e.what() << std::endl;
		return 1;
	}

	return 0;
}
