#include <locale>
#include <iostream>
#include "FileHandling.hpp"
#include "ExtractWrods.h"

void test(const char *file)
{
	std::cout << file << std::endl;
}

//Q2
void AfficherLigne(const std::string& line) {
	std::cout << "[" << line << "]" << std::endl;
}

//Q3
void AfficherMot(const std::string& mot) {
	std::cout << "[" << mot << "]" << std::endl;
}

int main()
{
	//std::cout << "Dossier courant : " << std::filesystem::current_path() << std::endl;
	// Mise en place de la locale pour que la conversion de casse (std::lower) puisse gérer les caratères accentués
	// Par défault la locale en C (codage ASCII 7 bits) ; sous Unix, la locale s'écrit "fr_FR"
	std::locale::global(std::locale("fr-FR"));
	//Q1==========================================
	//IterateOnFileDir<0, 10>("./textes/",test);

	//IterateOnFileDir<5, 12>("./textes/", test);
	
	//Q2=========================================
	//std::cout << "Extraction on first file" << std::endl;
	//ExtractWords("./textes/1.txt", AfficherLigne);

	//IterateOnFileDir<0, 5>("./textes/", [](const char* file)        // called for each FILE
	//	{
	//		int numero = 0;
	//		ExtractWords(file, [&numero](const std::string& ligne)       // called for each LINE
	//			{
	//				if (numero == 0) std::cout << ligne;   // line 0 = the title
	//				numero++;
	//			});
	//		std::cout << "   (" << numero << " lignes)" << std::endl;
	//	});

	//Q3
	std::cout << "========les mots de premier texte===========" << std::endl;
	ExtractWords("./textes/1.txt", AfficherMot);

	IterateOnFileDir<0, 5>("./textes/", [](const char* file)
		{
			int nb = 0;
			ExtractWords(file, [&nb](const std::string&) {nb++;});
			std::cout << file << ": " << nb << " word" << std::endl;
		});
	return(EXIT_SUCCESS);
}
