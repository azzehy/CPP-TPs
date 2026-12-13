#pragma once
#include <exception>
#include <string>

//Q15
class ImageException : public std::exception
{
public:
	enum class ErrorCode { OutOfRange, InvalidPixel, SizeMismatch };

	ImageException(ErrorCode code, const std::string& message) : Code(code), Message(message) {}

	ErrorCode getCode() const { return Code; }
	const std::string& getMessage() const { return Message; }
	const char* what() const noexcept override { return Message.c_str(); }

private:
	ErrorCode Code;
	std::string Message;
};
