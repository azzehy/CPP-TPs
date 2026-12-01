#pragma once
#include<fstream>
#include<iostream>
#include<string>

template<class F>
void ExtractWords(const char* filename, F&& predicat) {
	std::cout << "Name of the file: " << filename << std::endl;
	std::ifstream flux(filename);
	if (!flux)
	{
		std::cerr << "Cant open the file: " << filename << std::endl;
		return;
	}
	
	std::string line;
	while (std::getline(flux, line)) {
		predicat(line);
	}
}