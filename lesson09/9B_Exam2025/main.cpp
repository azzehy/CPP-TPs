// Lesson 9B: predicates
// (2025 exam, questions 12 to 14. With lessons 4 and 7, the whole 2025 exam is done.)

#include "AnalyzeData.h"
#include "SensorManager.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

using namespace std;

// Predicate 1: a normal function.
bool HasNegativeValue(const RawBuffer& buffer)
{
	for (size_t i = 0; i < buffer.GetSize(); i++)
	{
		if (buffer[i] < 0)
			return true;    // found one: no need to read the rest
	}
	return false;
}

// Predicate 2: a FUNCTOR, an object that you call like a function, thanks to operator().
// Its advantage: it can keep a value (here Limit) in an attribute.
class HasValueAbove
{
public:
	HasValueAbove(int limit) : Limit(limit) {}

	bool operator()(const RawBuffer& buffer) const
	{
		for (size_t i = 0; i < buffer.GetSize(); i++)
		{
			if (buffer[i] > Limit)
				return true;
		}
		return false;
	}

private:
	int Limit;
};

int main()
{
	srand(static_cast<unsigned>(time(nullptr)));

	SensorManager manager;
	manager.AddSensor(new LidarSensor(5));
	manager.AddSensor(new ThermalSensor(3));
	manager.AddSensor(new LidarSensor(4));
	manager.AddSensor(new ThermalSensor(2));

	vector<RawBuffer> data = manager.collectAllData();

	cout << "buffers: " << data.size() << endl;
	for (const RawBuffer& buffer : data)
	{
		for (size_t i = 0; i < buffer.GetSize(); i++)
			cout << buffer[i] << " ";
		cout << endl;
	}

	// Q13: a LAMBDA. [limit] copies limit into the lambda, so it can use it.
	size_t limit = 2;
	cout << "more than " << limit << " values: "
		<< analyzeData(data, [limit](const RawBuffer& buffer) { return buffer.GetSize() > limit; }) << endl;

	// Q14: the same analyzeData, with a function and with a functor.
	// HasNegativeValue has no (): I give the function itself, I don't call it.
	cout << "with a negative value: " << analyzeData(data, HasNegativeValue) << endl;
	cout << "with a value above 80: " << analyzeData(data, HasValueAbove(80)) << endl;

	cout << "errors: " << manager.GetErrorLog().size() << endl;

	return 0;
}
