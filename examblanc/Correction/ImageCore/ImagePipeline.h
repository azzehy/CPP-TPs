#pragma once
#include "ImageException.h"
#include "ImageFilter.h"
#include "PixelBuffer.h"
#include <string>
#include <vector>

//Q9
class ImagePipeline
{
public:
	ImagePipeline() = default;

	~ImagePipeline()
	{
		for (ImageFilter* filter : Filters)
			delete filter;
	}

	// Une copie contiendrait les mêmes adresses : les deux pipelines libéreraient les mêmes filtres.
	ImagePipeline(const ImagePipeline&) = delete;
	ImagePipeline& operator=(const ImagePipeline&) = delete;

	void addFilter(ImageFilter* filter) { Filters.push_back(filter); }

	PixelBuffer process(const PixelBuffer& input)
	{
		PixelBuffer result(input);
		for (ImageFilter* filter : Filters)
		{
			//Q17
			try
			{
				result = filter->apply(result);
			}
			catch (const ImageException& e)
			{
				ErrorLog.push_back(e.getMessage());
			}
		}
		return result;
	}

	//Q10
	int changeAllOffsets(int delta)
	{
		int count = 0;
		for (ImageFilter* filter : Filters)
		{
			BrightnessFilter* brightness = dynamic_cast<BrightnessFilter*>(filter);
			if (brightness != nullptr)
			{
				brightness->setOffset(brightness->getOffset() + delta);
				count++;
			}
		}
		return count;
	}

	//Q17
	const std::vector<std::string>& getErrorLog() const { return ErrorLog; }

private:
	std::vector<ImageFilter*> Filters;
	std::vector<std::string> ErrorLog;
};
