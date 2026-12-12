#pragma once
#include <stdexcept>

// Everything is in the .h file, there is no Array.cpp.
// WHY: the compiler needs the full code to create Array<5, int>.
// With a .cpp, you get the linker error LNK2019.

namespace Amoi
{
	// Q1: CLASS template with two parameters.
	// N is a number, T is a type. Both must be known when you compile.
	template <int N, typename T>
	class Array
	{
	public:
		// Q2: const, so it works on a const Array&
		int size() const { return N; }

		// Q4: two versions, as in RawBuffer (lesson 4).
		// The first one allows  a[0] = 5;  the second one reads a const Array.
		T& operator[](int i)
		{
			CheckIndex(i);
			return Data[i];
		}

		const T& operator[](int i) const
		{
			CheckIndex(i);
			return Data[i];
		}

	protected:
		// Q3: the size is known when you compile, so there is no new, and no delete.
		// That's why this class has no destructor and no copy functions to write.
		// = {} sets every value to 0.
		T Data[N] = {};

	private:
		void CheckIndex(int i) const
		{
			// i is an int, so it can be negative: both tests are needed
			if (i < 0 || i >= N)
				throw std::out_of_range("Array: bad index");
		}
	};
}
