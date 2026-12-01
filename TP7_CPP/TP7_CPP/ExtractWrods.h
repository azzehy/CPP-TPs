#pragma once
#include<fstream>
#include<iostream>
#include<string>
#include<regex>

template<class F>
void ExtractWords(const char* filename, F&& predicat) {

	//Q3
	std::regex pattern(R"#(\w[\w\-]*)#");


	std::ifstream flux(filename);
	if (!flux)
	{
		std::cerr << "Cant open the file: " << filename << std::endl;
		return;
	}


	std::string line;
	int numLigne = 0;
	while (std::getline(flux, line))
	{
		int numMot = 0;
		std::sregex_iterator fin;

		for (std::sregex_iterator it(line.begin(), line.end(), pattern); it != fin; ++it)
		{
			if (!predicat(line, numLigne, numMot, it->str()))
				break;

			numMot++;
		}
		numLigne++;
	}
}