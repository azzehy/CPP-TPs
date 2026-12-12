#pragma once

// FUNCTION template. T is a type that the compiler replaces:
// Max(3, 7) uses T = int, Max(2.5, 1.0) uses T = double.
// const T&: T may be a big object (a string...), so no copy (lesson 1).
template <typename T>
T Max(const T& a, const T& b)
{
	if (a < b)      // so T must have an operator<
		return b;
	return a;
}
