#pragma once
#include "ImageException.h"
#include "PixelBuffer.h"
#include <cstddef>
#include <vector>

//Q11
template <typename Predicate>
std::vector<std::size_t> selectMatching(const std::vector<PixelBuffer>& images, Predicate predicate)
{
	std::vector<std::size_t> indices;
	for (std::size_t i = 0; i < images.size(); i++)
	{
		if (predicate(images[i]))
			indices.push_back(i);
	}
	return indices;
}

//Q12
class DarkDetector
{
public:
	DarkDetector(double threshold) : Threshold(threshold) {}

	bool operator()(const PixelBuffer& image) const
	{
		if (image.getSize() == 0)
			return false;

		double sum = 0;
		for (std::size_t i = 0; i < image.getSize(); i++)
			sum += image[i];
		return sum / image.getSize() < Threshold;
	}

private:
	double Threshold;
};

//Q13
template <typename T, typename U>
auto addVectors(const std::vector<T>& a, const std::vector<U>& b)
{
	//Q16
	if (a.size() != b.size())
		throw ImageException(ImageException::ErrorCode::SizeMismatch, "vecteurs de tailles differentes");

	std::vector<decltype(T() + U())> result;
	for (std::size_t i = 0; i < a.size(); i++)
		result.push_back(a[i] + b[i]);
	return result;
}
