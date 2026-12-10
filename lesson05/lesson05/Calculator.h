#pragma once
#include<iostream>

class Calculator
{
public:
	Calculator(double v = 0);
	// these are all uncessary because we are dealing with wher ecopy and move happens automtaically unlike in rawbuffer
	//~Calculator();
	////copy
	//Calculator(const Calculator& other);
	//Calculator& operator=(const Calculator& other);

	////move
	//Calculator(Calculator&& other) noexcept;
	//Calculator& operator=(Calculator&& other) noexcept;
	
	//operators
	Calculator& operator+=(const Calculator& other);
	Calculator& operator-=(const Calculator& other);
	Calculator& operator*=(const Calculator& other);
	Calculator& operator/=(const Calculator& other);
	
	friend std::ostream& operator<<(std::ostream& os, const Calculator& c);


private:
	double Value;
};

Calculator operator+(const Calculator& a, const Calculator& b);
Calculator operator-(const Calculator& a, const Calculator& b);
Calculator operator*(const Calculator& a, const Calculator& b);
Calculator operator/(const Calculator& a, const Calculator& b);
