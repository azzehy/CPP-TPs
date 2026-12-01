#include <locale>
#include <iostream>
#include "FileHandling.hpp"
#include "ExtractWrods.h"
#include "CWordStat.h"



//Q2
void AfficherLigne(const std::string& line) {
	std::cout << "[" << line << "]" << std::endl;
}

//Q3
void AfficherMot(const std::string& mot) {
	std::cout << "[" << mot << "]" << std::endl;
}

//Q4
bool AfficherDebutLigne(const std::string& ligne, int numLigne, int numMot, const std::string& mot)
{
	if (numMot == 0)
		std::cout << "-- ligne " << numLigne << " (" << ligne.size() << " caracteres)" << std::endl;
	std::cout << "   mot " << numMot << " : " << mot << std::endl;
	return numMot < 4;
}

CWordStat stats;
void test(const char* file)
{
	//std::cout << file << std::endl;
	ExtractWords(file, stats);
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

	//Q3=========================================
	//std::cout << "========les mots de premier texte===========" << std::endl;
	//ExtractWords("./textes/1.txt", AfficherMot);

	//IterateOnFileDir<0, 5>("./textes/", [](const char* file)
	//	{
	//		int nb = 0;
	//		ExtractWords(file, [&nb](const std::string&) {nb++;});
	//		std::cout << file << ": " << nb << " word" << std::endl;
	//	});

	//Q4=========================================
	//5 premie ligne de 
	//ExtractWords("./textes/1.txt", AfficherDebutLigne);

	//std::cout << std::endl << "===== Titre des 5 premiers fichiers =====" << std::endl;
	//IterateOnFileDir<0, 5>("./textes/", [](const char* file)
	//	{
	//		std::cout << file << " : ";
	//		ExtractWords(file, [](const std::string& ligne, int numLigne, int, const std::string&)
	//			{
	//				if (numLigne == 0) std::cout << ligne;
	//				return false;
	//			});
	//		std::cout << std::endl;
	//	});

	//std::cout << std::endl << "===== Nombre de mots des 5 premiers fichiers =====" << std::endl;
	//IterateOnFileDir<0, 5>("./textes/", [](const char* file)
	//	{
	//		int nb = 0;
	//		ExtractWords(file, [&nb](const std::string&, int, int, const std::string&)
	//			{
	//				nb++;
	//				return true;   // true : on continue avec le mot suivant
	//			});
	//		std::cout << file << " : " << nb << " mots" << std::endl;
	//	});


	//Q5=========================================
	ExtractWords("./textes/1.txt", [](const std::string&, int numLigne, int numMot, const std::string& mot)
		{
			std::cout << "ligne " << numLigne << ", mot " << numMot << " : " << mot << std::endl;
			return numMot < 5;
		});

	//Q6
	IterateOnFileDir<100>("./textes/", test);
	std::cout << "Mots lus (occurrences) : " << stats.GetNbOccurrences() << std::endl;
	std::cout << "Mots differents        : " << stats.GetNbMotsDifferents() << std::endl;

	//Q7
	std::vector<CMotFrequence> tries = stats.Trier();
	std::cout << std::endl << "===== Question 7 : les 15 mots les plus frequents =====" << std::endl;
	for (size_t i = 0; i < 15 && i < tries.size(); i++)
		std::cout << i + 1 << ". " << tries[i].first << " : " << tries[i].second << std::endl;
	std::cout << "... et les 3 derniers :" << std::endl;
	for (size_t i = tries.size() >= 3 ? tries.size() - 3 : 0; i < tries.size(); i++)
		std::cout << i + 1 << ". " << tries[i].first << " : " << tries[i].second << std::endl;

	//Q8
	std::cout << std::endl << "===== Question 8 : stop words list =====" << std::endl;
	size_t nbStop = stats.EcrireStopWords("stopwords.txt");
	std::cout << "Mots trop frequents : rangs 1 a " << tries.size() / 100 << std::endl;
	std::cout << "Mots trop rares     : rangs " << tries.size() / 5 + 1 << " a " << tries.size() << std::endl;
	std::cout << nbStop << " mots ecrits dans stopwords.txt" << std::endl;

	return(EXIT_SUCCESS);
}
