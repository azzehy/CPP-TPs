#pragma once
#include <stdexcept>   // std::runtime_error
#include <string>

// The same class as in exercise 6C: my own exception type for a broken sensor.
// "A SensorFailure IS A runtime_error", so it already has what(), which returns the message.
class SensorFailure : public std::runtime_error
{
public:
	// The message is passed on to runtime_error, which stores it.
	SensorFailure(const std::string& message) : std::runtime_error(message) {}
};
