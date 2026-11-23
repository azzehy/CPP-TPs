#include <locale>
#include <iostream>
#include "FileHandling.hpp"
#include <filesystem>   // at the top, with the other #include

void test(const char *file)
{
	std::cout << file << std::endl;
}

int main()
{
	std::cout << "Dossier courant : " << std::filesystem::current_path() << std::endl;
	// Mise en place de la locale pour que la conversion de casse (std::lower) puisse gérer les caratères accentués
	// Par défault la locale en C (codage ASCII 7 bits) ; sous Unix, la locale s'écrit "fr_FR"
	std::locale::global(std::locale("fr-FR"));
	std::cout << "m working" << std::endl;
	//...
	IterateOnFileDir<0, 10>("./textes/",test);

	IterateOnFileDir<5, 12>("./textes/", test);
	//...

	return(EXIT_SUCCESS);
}
