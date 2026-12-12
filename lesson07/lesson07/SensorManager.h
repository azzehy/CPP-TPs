#pragma once
#include "RawBuffer.h"
#include "Sensor.h"
#include "SensorFailure.h"
#include <string>
#include <vector>

// =====================================================================
//  SensorManager: owns all the sensors, and reads them all at once.
//  (questions 10, 16 and 17)
// =====================================================================
class SensorManager
{
public:
	// Same reason as in Sensor: I write a constructor below (the deleted one),
	// so I have to ask for the default one.
	SensorManager() = default;

	// The manager OWNS the sensors, so it is the one that deletes them.
	// One delete per sensor, and it uses the virtual destructor of Sensor.
	~SensorManager()
	{
		for (Sensor* sensor : Sensors)
			delete sensor;
	}

	// Not copyable. A copy would contain the same addresses,
	// so both managers would delete the same sensors: crash.
	// (The crash of lesson 3. Here I forbid the copy instead of writing one.)
	SensorManager(const SensorManager&) = delete;
	SensorManager& operator=(const SensorManager&) = delete;

	// Usage:  manager.AddSensor(new LidarSensor(5));
	// From now on the sensor belongs to the manager: don't delete it in main.
	void AddSensor(Sensor* sensor) { Sensors.push_back(sensor); }

	// QUESTION 10: read every sensor and return all the buffers.
	// QUESTION 16: a broken sensor must not stop the others.
	std::vector<RawBuffer> collectAllData()
	{
		std::vector<RawBuffer> results;

		for (std::size_t i = 0; i < Sensors.size(); i++)
		{
			// try INSIDE the loop, exactly like 6C:
			// after a catch, the loop goes on with the next sensor.
			try
			{
				// Sensors[i] is a Sensor*, but the REAL object decides
				// which acquireData() runs: Lidar or Thermal (polymorphism).
				// If it throws, push_back doesn't run: nothing is stored.
				// If it works, the buffer is MOVED into the vector, not copied.
				results.push_back(Sensors[i]->acquireData());
			}
			catch (const SensorFailure& e)
			{
				// to_string turns the number into text, so + can join everything.
				ErrorLog.push_back("sensor " + std::to_string(i) + ": " + e.what());
			}
		}

		return results;   // by value: a local variable is never returned by reference
	}

	// QUESTION 17: lets main read the journal.
	// const & : no copy, and main can't modify it.
	// WHY is a reference allowed here, and not in acquireData()?
	// ErrorLog is an attribute: it still exists after the function ends.
	// A local variable would be destroyed.
	const std::vector<std::string>& GetErrorLog() const { return ErrorLog; }

private:
	// A vector of POINTERS. vector<Sensor> is impossible: Sensor is abstract,
	// and the two kinds of sensors can only share a vector through Sensor*.
	std::vector<Sensor*> Sensors;

	// The error journal. It is an attribute, so it is still there
	// when main asks for it after collectAllData().
	std::vector<std::string> ErrorLog;
};
