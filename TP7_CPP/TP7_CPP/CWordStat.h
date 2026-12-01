#pragma once
#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using CMotFrequence = std::pair<std::string, int>;

class CWordStat
{
public:
	//Q6
	bool operator()(const std::string&, int, int, const std::string& mot)
	{
		Compteur[mot]++;
		NbOccurrences++;
		return true;
	}

	size_t GetNbMotsDifferents() const { return Compteur.size(); }
	unsigned long GetNbOccurrences() const { return NbOccurrences; }

	//Q7
	std::vector<CMotFrequence> Trier() const
	{
		std::vector<CMotFrequence> mots(Compteur.begin(), Compteur.end());

		std::sort(mots.begin(), mots.end(),
			[](const CMotFrequence& a, const CMotFrequence& b)
			{
				if (a.second != b.second)
					return a.second > b.second;
				return a.first < b.first;
			});
		return mots;
	}

	//Q8
	size_t EcrireStopWords(const char* fichier) const
	{
		std::vector<CMotFrequence> mots = Trier();
		size_t total = mots.size();
		size_t finFrequents = total / 100;
		size_t debutRares = total / 5;

		std::ofstream sortie(fichier);
		if (!sortie)
		{
			std::cerr << "Impossible de creer le fichier " << fichier << std::endl;
			return 0;
		}

		size_t nbEcrits = 0;
		for (size_t i = 0; i < finFrequents; i++, nbEcrits++)
			sortie << mots[i].first << '\n';
		for (size_t i = debutRares; i < total; i++, nbEcrits++)
			sortie << mots[i].first << '\n';
		return nbEcrits;
	}

private:
	std::map<std::string, int> Compteur;   // mot -> nombre doccurrences
	unsigned long NbOccurrences = 0;        // nombre total de mots lus
};
