#pragma once
#include <stdexcept>   // std::runtime_error
#include <string>

// My own exception class.
// WHY: with its own type, a catch can react to sensor failures only,
// and let the other errors go through.
//
// ": public std::runtime_error" means "a SensorFailure IS A runtime_error".
// It inherits everything runtime_error has, including what(), which returns the message.
class SensorFailure : public std::runtime_error
{
public:
	// A runtime_error needs a message when it is built, so I pass mine on to it.
	// That's all there is to do, so the body {} is empty.
	SensorFailure(const std::string& message) : std::runtime_error(message) {}
};
