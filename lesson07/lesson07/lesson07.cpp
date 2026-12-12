// lesson07.cpp : exercise 7B, the sensor manager
// (2025 exam, questions 10, 11 and 15 to 17)

#include "lesson07.h"
#include "SensorManager.h"
#include <cstdlib>     // srand
#include <ctime>       // time
#include <string>
#include <vector>

using namespace std;

// const&: I only read the buffer, so no copy and no modification (lesson 1).
void PrintBuffer(const RawBuffer& buffer)
{
	for (size_t i = 0; i < buffer.GetSize(); i++)
		cout << buffer[i] << " ";
	cout << endl;
}

int main()
{
	// Starts the random numbers from the current time. ONCE, at the start of main.
	srand(static_cast<unsigned>(time(nullptr)));

	// These { } are only here for the memory check at the end of main:
	// everything created inside is destroyed at the closing }.
	{
		// QUESTION 11: several sensors, all owned by the manager.
		// There is no delete in main: ~SensorManager does it.
		SensorManager manager;
		manager.AddSensor(new LidarSensor(5));     // sensor 0
		manager.AddSensor(new ThermalSensor(3));   // sensor 1
		manager.AddSensor(new LidarSensor(4));     // sensor 2
		manager.AddSensor(new ThermalSensor(2));   // sensor 3

		// One call reads the four sensors.
		vector<RawBuffer> data = manager.collectAllData();

		cout << "buffers: " << data.size() << endl;
		for (const RawBuffer& buffer : data)
			PrintBuffer(buffer);

		// QUESTION 17: show the journal.
		// The lidars fail at random, so run the program several times:
		// you will see 0, 1 or 2 errors.
		cout << "errors: " << manager.GetErrorLog().size() << endl;
		for (const string& message : manager.GetErrorLog())
			cout << "- " << message << endl;

	}   // data and manager are destroyed here, so the 4 sensors are deleted

	// 0 = every buffer gave its memory back, even when a sensor failed.
	cout << "memory: " << RawBuffer::GetAllocatedMemory() << endl;

	return 0;
}

// QUESTION (7A): what happens without "virtual" in front of ~Sensor()?
// "- LidarSensor" and "- ThermalSensor" are missing from the output.
// The manager only has Sensor*, so "delete sensor" would only call ~Sensor().
// It is dangerous because the child's destructor never runs:
// if the child owned memory (new), that memory would never be freed.
