// Lesson 9A: lambdas
// (2022 exam, exercise 1, questions 5 and 6)

#include "Array.h"
#include <iostream>

using namespace std;

int main()
{
	Amoi::Array<5, int> values = { 4, 8, 15, 16, 23 };

	// SUM
	// The lambda is the function that Aggregate calls on each value.
	// [&sum]: the lambda uses MY variable sum, not a copy, so it can change it.
	int sum = 0;
	values.Aggregate([&sum](int x) { sum += x; });
	cout << "sum = " << sum << endl;

	// MEAN
	// int / int cuts the decimals: 66 / 5 gives 13. So I convert to double BEFORE dividing.
	cout << "mean = " << static_cast<double>(sum) / values.size() << endl;

	// MIN and MAX
	// Start from the first value, not from 0: with 0, the min would be wrong here.
	int min = values[0];
	int max = values[0];
	values.Aggregate([&min, &max](int x)
		{
			if (x < min)
				min = x;
			if (x > max)
				max = x;
		});
	cout << "min = " << min << ", max = " << max << endl;

	return 0;
}
