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

	
private:
	std::map<std::string, int> Compteur;   // mot -> nombre doccurrences
	unsigned long NbOccurrences = 0;        // nombre total de mots lus
};
