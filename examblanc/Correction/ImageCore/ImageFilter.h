#pragma once
#include "ImageException.h"
#include "PixelBuffer.h"
#include <cstddef>

//Q7
class ImageFilter
{
public:
	ImageFilter() = default;

	// Sans virtual, delete sur un ImageFilter* n'appellerait pas le destructeur de la classe dérivée (comportement indéfini).
	virtual ~ImageFilter() = default;

	ImageFilter(const ImageFilter&) = delete;
	ImageFilter& operator=(const ImageFilter&) = delete;
	ImageFilter(ImageFilter&&) = delete;
	ImageFilter& operator=(ImageFilter&&) = delete;

	virtual PixelBuffer apply(const PixelBuffer& input) const = 0;
};

//Q8
class BrightnessFilter : public ImageFilter
{
public:
	BrightnessFilter(int offset) : Offset(offset) {}

	int getOffset() const { return Offset; }
	void setOffset(int offset) { Offset = offset; }

	PixelBuffer apply(const PixelBuffer& input) const override
	{
		PixelBuffer result(input);
		for (std::size_t i = 0; i < result.getSize(); i++)
		{
			result[i] += Offset;

			//Q16
			if (result[i] < 0 || result[i] > 255)
				throw ImageException(ImageException::ErrorCode::InvalidPixel, "pixel hors de l'intervalle 0-255");
		}
		return result;
	}

private:
	int Offset;
};

//Q8
class InvertFilter : public ImageFilter
{
public:
	PixelBuffer apply(const PixelBuffer& input) const override
	{
		PixelBuffer result(input);
		for (std::size_t i = 0; i < result.getSize(); i++)
			result[i] = 255 - result[i];
		return result;
	}
};
