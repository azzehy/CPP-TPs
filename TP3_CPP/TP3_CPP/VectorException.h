#include<exception>
#include<string>
#include <utility>

class VectorException : public std::exception {
public:
	enum ErrorCode {
		Overflow,
		DimensionMismatch,
		DivisionByZero,
		Unknown
	};

	VectorException(ErrorCode code, std::string description)
		:Code(code), Description(std::move(description))
	{

	}

	ErrorCode GetCode() const noexcept { return Code; }
	const std::string& GetDescription() const noexcept { return Description; }


	const char* what() const noexcept override { return Description.c_str(); }

	static const char* CodeToString(ErrorCode code) noexcept
	{
		switch (code)
		{
		case Overflow:          return "Overflow";
		case DimensionMismatch: return "DimensionMismatch";
		case DivisionByZero:    return "DivisionByZero";
		default:                return "Unknown";
		}
	}

private:
	ErrorCode Code;
	std::string Description;
};