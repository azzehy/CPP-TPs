#pragma once
#include <algorithm>   // sort
#include <fstream>     // ifstream
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>     // pair
#include <vector>

class WordCounter
{
public:
	// 1. A SET keeps unique values and searches fast.
	//    Perfect for the question "is this word in the list?"
	WordCounter(const std::set<std::string>& stopWords) : StopWords(stopWords) {}

	// 2. Reads the file and counts each word.
	void ReadFile(const std::string& filename)
	{
		std::ifstream file(filename);
		if (!file)   // true if the file could not be opened
			throw std::runtime_error("Cannot open " + filename);

		// file >> word reads one word. It becomes false at the end of the file.
		std::string word;
		while (file >> word)
		{
			// count() gives 1 if the word is in the set, 0 if not
			if (StopWords.count(word) == 0)
				Count[word]++;   // a new word is created with 0, then ++ makes it 1
		}
	}

	// 3. The words, from the most frequent to the least frequent.
	//    A map is always sorted by KEY (the word). To sort by VALUE (the number),
	//    I copy it into a vector of pairs: first = the word, second = the number.
	std::vector<std::pair<std::string, int>> GetMostFrequent() const
	{
		std::vector<std::pair<std::string, int>> result(Count.begin(), Count.end());

		// The lambda answers: "must a come BEFORE b?"
		std::sort(result.begin(), result.end(),
			[](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b)
			{
				if (a.second != b.second)
					return a.second > b.second;   // the biggest number first
				return a.first < b.first;         // same number: alphabetical order
			});

		return result;
	}

private:
	std::map<std::string, int> Count;     // word -> number of times
	std::set<std::string> StopWords;      // words to ignore
};
