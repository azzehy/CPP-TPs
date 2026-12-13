#pragma once
#include <initializer_list>
#include <stdexcept>

// The Array of lesson 8, with two additions: the constructors and Aggregate.

namespace Amoi
{
	template <int N, typename T>
	class Array
	{
	public:
		// I write a constructor below, so I have to ask for the default one (lesson 7).
		Array() = default;

		// Allows:  Array<5, int> a = { 4, 8, 15, 16, 23 };
		// An initializer_list has no [], so I read it with a for (... : ...) loop.
		Array(std::initializer_list<T> values)
		{
			int i = 0;
			for (const T& v : values)
			{
				(*this)[i] = v;   // uses operator[], so too many values throw an exception
				i++;
			}
		}

		int size() const { return N; }

		// Q5: calls f on each value of the array.
		// F is a template parameter, so f can be a function, a lambda or a functor.
		template <typename F>
		void Aggregate(F f) const
		{
			for (int i = 0; i < N; i++)
				f(Data[i]);
		}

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
		T Data[N] = {};

	private:
		void CheckIndex(int i) const
		{
			if (i < 0 || i >= N)
				throw std::out_of_range("Array: bad index");
		}
	};
}
