#pragma once
#include "RawBuffer.h"
#include "SensorFailure.h"
#include <cstdlib>     // rand
#include <iostream>

// =====================================================================
//  Sensor: the BASE class. It says what every sensor can do,
//  but not how. Each child class says how.
// =====================================================================
class Sensor
{
public:
	// I write constructors below (the deleted ones), so the compiler no longer
	// gives me the default one. Without this line, the children don't compile.
	Sensor() = default;

	// VIRTUAL destructor: "detruite de maniere polymorphique" in the subject.
	// We will write:  Sensor* s = new LidarSensor(5);  delete s;
	// s is a Sensor*, but the real object is a LidarSensor.
	// virtual = look at the REAL object, so ~LidarSensor runs, then ~Sensor.
	virtual ~Sensor() { std::cout << "- Sensor" << std::endl; }

	// Not copyable: these two functions are forbidden.
	Sensor(const Sensor&) = delete;
	Sensor& operator=(const Sensor&) = delete;

	// Not movable: these two as well.
	Sensor(Sensor&&) = delete;
	Sensor& operator=(Sensor&&) = delete;

	// "= 0" means: no code here, each child MUST write its own version.
	// Because of this line, Sensor is ABSTRACT: "Sensor s;" doesn't compile.
	//
	// QUESTION 8: is it a good idea to return a RawBuffer?
	// Yes. The array is never copied: the buffer is built directly in its final place,
	// or moved (move constructor, lesson 4B: we only take the pointer).
	// It is also easier to use: with a reference parameter, the caller would have to
	// create a buffer first, without knowing which size the sensor needs.
	virtual RawBuffer acquireData() = 0;
};

// =====================================================================
//  LidarSensor: ": public Sensor" means "a LidarSensor IS A Sensor".
// =====================================================================
class LidarSensor : public Sensor
{
public:
	// I only remember how many values to produce. The buffer is created later.
	LidarSensor(std::size_t numberOfValues) : NumberOfValues(numberOfValues) {}

	~LidarSensor() { std::cout << "- LidarSensor" << std::endl; }

	// override: "I replace the function of the base class".
	// If I make a typo in the name, the compiler tells me.
	RawBuffer acquireData() override
	{
		// QUESTION 15: this sensor fails at random.
		// rand() % 2 gives 0 or 1, so it fails about one time out of two.
		// throw leaves the function immediately: no buffer is created.
		// The catch is in SensorManager::collectAllData().
		if (rand() % 2 == 0)
			throw SensorFailure("lidar has no signal");

		const int min = 0;
		const int max = 100;

		RawBuffer data(NumberOfValues);              // 1. create the buffer
		for (std::size_t i = 0; i < data.GetSize(); i++)
			data[i] = rand() % (max - min + 1) + min;  // 2. fill it
		return data;                                 // 3. give it to the caller

		// The formula: rand() % 101 gives 0 to 100, then "+ min" moves the start.
	}

private:
	std::size_t NumberOfValues;
};

// =====================================================================
//  ThermalSensor: same structure, only the range changes (-20 to 50).
// =====================================================================
class ThermalSensor : public Sensor
{
public:
	ThermalSensor(std::size_t numberOfValues) : NumberOfValues(numberOfValues) {}

	~ThermalSensor() { std::cout << "- ThermalSensor" << std::endl; }

	RawBuffer acquireData() override
	{
		const int min = -20;
		const int max = 50;

		RawBuffer data(NumberOfValues);
		for (std::size_t i = 0; i < data.GetSize(); i++)
			data[i] = rand() % (max - min + 1) + min;
		return data;
	}

private:
	std::size_t NumberOfValues;
};
