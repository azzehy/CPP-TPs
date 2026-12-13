#pragma once
#include <cstddef>
#include <iostream>

//Q1
class PixelBuffer
{
public:
	//Q2
	PixelBuffer(std::size_t size, int value = 0);
	~PixelBuffer();

	//Q3
	PixelBuffer(const PixelBuffer& other);
	PixelBuffer& operator=(const PixelBuffer& other);

	//Q4
	PixelBuffer(PixelBuffer&& other) noexcept;
	PixelBuffer& operator=(PixelBuffer&& other) noexcept;

	//Q5
	int& operator[](std::size_t index);
	const int& operator[](std::size_t index) const;

	std::size_t getSize() const;
	static std::size_t getAllocatedMemory();

private:
	int* Array;
	std::size_t Size;
	static std::size_t AllocatedMemory;

	void checkIndex(std::size_t index) const;
};

//Q6
std::ostream& operator<<(std::ostream& os, const PixelBuffer& image);
