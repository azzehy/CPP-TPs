#include <locale>
#include <iostream>
#include "FileHandling.hpp"
#include "ExtractWrods.h"
#include "CWordStat.h"
#include "CIndex.h"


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
	//=====================================================================================================================
	//std::cout << "Dossier courant : " << std::filesystem::current_path() << std::endl;
	// Mise en place de la locale pour que la conversion de casse (std::lower) puisse gérer les caratères accentués
	// Par défault la locale en C (codage ASCII 7 bits) ; sous Unix, la locale s'écrit "fr_FR"
	std::locale::global(std::locale("fr-FR"));
	std::locale::global(std::locale("fr-FR"));

	//Q1
	IterateOnFileDir<0, 5>("./textes/", [](const char* file) { std::cout << file << std::endl; });

	//Q2 Q5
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
	for (size_t i = 0; i < 15 && i < tries.size(); i++)
		std::cout << i + 1 << ". " << tries[i].first << " : " << tries[i].second << std::endl;
	std::cout << "... et les 3 derniers :" << std::endl;
	for (size_t i = tries.size() >= 3 ? tries.size() - 3 : 0; i < tries.size(); i++)
		std::cout << i + 1 << ". " << tries[i].first << " : " << tries[i].second << std::endl;

	//Q8
	size_t nbStop = stats.EcrireStopWords("stopwords.txt");
	std::cout << "Mots trop frequents : rangs 1 a " << tries.size() / 100 << std::endl;
	std::cout << "Mots trop rares     : rangs " << tries.size() / 5 + 1 << " a " << tries.size() << std::endl;
	std::cout << nbStop << " mots ecrits dans stopwords.txt" << std::endl;
	//=====================================================================================================================

	// Q1
	CIndex index("stopwords.txt");
	std::cout << "Stop words charges  : " << index.NbStopWords() << std::endl;

	// Q2 a Q5 
	IterateOnFileDir<1000>("./textes/", index);

	// Q6
	index.Calculate();
	std::cout << "Documents indexes   : " << index.NbDocuments() << std::endl;
	std::cout << "Mots dans l'index   : " << index.NbMots() << std::endl;

	// Verification : nombre de documents pour quelques mots
	for (const char* mot : { "Albanie", "corruption", "CENTRAFRIQUE", "licorne" })
		std::cout << mot << " : " << index.NbDocumentsAvec(mot) << " documents" << std::endl;
	//=====================================================================================================================

	for (const char* mot : { "croissante", "Licorne", "ALBANIE", "corruption", "déclarations", "Centrafrique" })
		index.PrintDocs(mot);
	//=====================================================================================================================

	std::cout << "Coeurs disponibles : " << std::thread::hardware_concurrency() << std::endl;

	//Q2
	std::cout << "Q2, une seule mesure avec 1 thread : " << index.MesurerTri(1, 1) << " ms" << std::endl;

	// Q3 a Q6
	// Q4
	for (int n : { 1, 2, 3, 4, 6, 8 })
	{
		double ms = index.MesurerTri(n, 10);
		std::cout << n << " thread(s) : " << ms << " ms en moyenne, resultat identique : "
			<< (index.ResultatIdentique() ? "oui" : "NON") << std::endl;
	}

	return(EXIT_SUCCESS);
}
