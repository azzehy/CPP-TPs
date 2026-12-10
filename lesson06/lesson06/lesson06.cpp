// lesson06.cpp : exercise 6C, the error journal
//
// Goal: read sensors 1 to 5. Some of them fail, but one failure
// must not stop the others from being read.

#include "lesson06.h"
#include "SensorFailure.h"
#include <string>      // string, to_string
#include <vector>      // vector

using namespace std;

// Returns the value of one sensor, or throws a SensorFailure if the sensor is broken.
int ReadSensor(int id)
{
	// "%" is the remainder of the division: an even number has a remainder of 0.
	// I test the error FIRST, then do the normal work.
	if (id % 2 == 0)
	{
		// to_string turns the number into text, so + can join it to the rest.
		// throw leaves the function immediately: the "return" below is not executed.
		throw SensorFailure("sensor " + to_string(id) + ": no signal");
	}

	return id * 10;
}

int main()
{
	vector<int> values;       // the good values
	vector<string> journal;   // the error messages

	// The try is INSIDE the loop.
	// When something throws, the program leaves the try and jumps to the catch.
	//   - try inside the loop: after the catch, we are still in the loop,
	//     so it goes on with the next sensor.
	//   - try around the loop: the first failure would leave the loop,
	//     and sensors 3, 4 and 5 would never be read.
	for (int id = 1; id <= 5; id++)
	{
		try
		{
			// This line does two things: first ReadSensor, then push_back.
			// If ReadSensor throws, push_back doesn't run: nothing wrong is stored.
			values.push_back(ReadSensor(id));
		}
		catch (const SensorFailure& e)   // by const&: no copy, read only
		{
			// The failure is handled here: I keep its message and continue.
			journal.push_back(e.what());
		}
	}

	// "for (int v : values)" means: for each int v in values.
	cout << "values: ";
	for (int v : values)
		cout << v << " ";
	cout << endl;

	// size() is the number of elements in the vector.
	cout << "errors: " << journal.size() << endl;

	// const string&: a string is an object, so I avoid copying it (lesson 1).
	for (const string& message : journal)
		cout << "- " << message << endl;

	return 0;
}
