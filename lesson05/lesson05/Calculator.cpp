#include "Calculator.h"
#include <iostream>
#include<stdexcept>

using namespace std;

Calculator::Calculator(double v): Value(v){}

//Calculator::~Calculator(){}
//
//////copy
//Calculator::Calculator(const Calculator& other): Value(other.Value){}
////
//Calculator& Calculator::operator=(const Calculator& other){
//	if (this == &other) return *this;
//	Value = other.Value;
//	return *this;
//}
//
//
////move
//Calculator::Calculator(Calculator&& other) noexcept : Value(other.Value) {
//	other.Value = 0;
//}
//
//Calculator& Calculator::operator=(Calculator&& other) noexcept {
//	if (this == &other) return *this;
//	Value = other.Value;
//	other.Value = 0;
//	return *this;
//}

//operators
Calculator& Calculator::operator+=(const Calculator& other) {
	Value += other.Value;
	return *this;
}
Calculator& Calculator::operator-=(const Calculator& other) {
	Value -= other.Value;
	return *this;
}
Calculator& Calculator::operator*=(const Calculator& other) {
	Value *= other.Value;
	return *this;
}
Calculator& Calculator::operator/=(const Calculator& other) {
	if (other.Value == 0) throw std::invalid_argument("Calculator: division by zero");
	Value /= other.Value;
	return *this;
}

std::ostream& operator<<(std::ostream& os, const Calculator& c) {
	os << c.Value;
	return os;
}

//outside
Calculator operator+(const Calculator& a, const Calculator& b) {
	Calculator result = a;
	result += b;
	return result;
}
Calculator operator-(const Calculator& a, const Calculator& b) {
	Calculator result = a;
	result -= b;
	return result;
}
Calculator operator*(const Calculator& a, const Calculator& b) {
	Calculator result = a;
	result *= b;
	return result;
}
Calculator operator/(const Calculator& a, const Calculator& b) {
	Calculator result = a;
	result /= b;
	return result;
}
