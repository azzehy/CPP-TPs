// Lesson 8: templates
// (2022 exam, exercise 1, questions 1 to 4)

#include "Array.h"
#include "Max.h"
#include <iostream>
#include <string>

using namespace std;

// N and T are template parameters here too, so this works for every Array.
template <int N, typename T>
void Print(const Amoi::Array<N, T>& a)
{
	for (int i = 0; i < a.size(); i++)
		cout << a[i] << " ";
	cout << endl;
}

int main()
{
	// One function, three types. The compiler finds T by itself.
	cout << Max(3, 7) << endl;
	cout << Max(2.5, 1.0) << endl;
	cout << Max(string("chat"), string("chien")) << endl;   // alphabetical order

	// For a class, I have to write the parameters between < >.
	Amoi::Array<5, int> numbers;
	for (int i = 0; i < numbers.size(); i++)
		numbers[i] = i * 10;
	Print(numbers);

	Amoi::Array<2, string> words;
	words[0] = "bonjour";
	words[1] = "Nantes";
	Print(words);

	// The copy works, and I wrote nothing for it.
	Amoi::Array<5, int> copy = numbers;
	copy[0] = 99;
	cout << "numbers[0] = " << numbers[0] << ", copy[0] = " << copy[0] << endl;

	try
	{
		numbers[5] = 1;   // the valid indexes are 0 to 4
	}
	catch (const out_of_range& e)
	{
		cout << e.what() << endl;
	}

	return 0;
}
