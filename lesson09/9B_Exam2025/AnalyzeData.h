#pragma once
#include "RawBuffer.h"
#include <cstddef>
#include <vector>

// Q12: counts the buffers that respect the criterion.
// A PREDICATE is a function that answers true or false.
// Predicate is a template parameter, so it can be a function, a lambda or a functor.
// const& twice: the buffers are big, I never want to copy them.
template <typename Predicate>
std::size_t analyzeData(const std::vector<RawBuffer>& data, Predicate predicate)
{
	std::size_t count = 0;
	for (const RawBuffer& buffer : data)
	{
		if (predicate(buffer))
			count++;
	}
	return count;
}
