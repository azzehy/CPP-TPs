// Lesson 10: vector, map, set, sort, and reading a file
// (a small version of TP7)

#include "WordCounter.h"
#include <iostream>

using namespace std;

int main()
{
	try
	{
		WordCounter counter({ "le", "la", "et" });
		counter.ReadFile(DATA_DIR "text.txt");

		// auto: the compiler writes the type for me (pair<string, int>)
		for (const auto& p : counter.GetMostFrequent())
			cout << p.first << ": " << p.second << endl;

		counter.ReadFile(DATA_DIR "missing.txt");
	}
	catch (const exception& e)
	{
		cout << e.what() << endl;
	}

	return 0;
}
