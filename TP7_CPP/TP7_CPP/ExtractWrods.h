#pragma once
#include<fstream>
#include<iostream>
#include<string>
#include<regex>

template<class F>
void ExtractWords(const char* filename, F&& predicat) {
	std::cout << "Name of the file: " << filename << std::endl;
	std::ifstream flux(filename);
	if (!flux)
	{
		std::cerr << "Cant open the file: " << filename << std::endl;
		return;
	}

	std::regex pattern(R"#(\w[\w\-]*)#");

	std::string line;
	while (std::getline(flux, line))
	{
		std::sregex_iterator debut(line.begin(), line.end(), pattern);
		std::sregex_iterator fin;

		for (std::sregex_iterator it = debut; it != fin; ++it)
			predicat(it->str());
	}
	
	//while (std::getline(flux, line)) {
	//	predicat(line);
	//}
}