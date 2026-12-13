#include "PixelBuffer.h"
#include "ImageException.h"

//Q1
std::size_t PixelBuffer::AllocatedMemory = 0;

std::size_t PixelBuffer::getSize() const { return Size; }
std::size_t PixelBuffer::getAllocatedMemory() { return AllocatedMemory; }

//Q2
PixelBuffer::PixelBuffer(std::size_t size, int value) : Array(new int[size]), Size(size)
{
	for (std::size_t i = 0; i < Size; i++)
		Array[i] = value;
	AllocatedMemory += Size * sizeof(int);
}

PixelBuffer::~PixelBuffer()
{
	delete[] Array;
	AllocatedMemory -= Size * sizeof(int);
}

//Q3
PixelBuffer::PixelBuffer(const PixelBuffer& other) : Array(new int[other.Size]), Size(other.Size)
{
	for (std::size_t i = 0; i < Size; i++)
		Array[i] = other.Array[i];
	AllocatedMemory += Size * sizeof(int);
}

// Sans ce test, a = a ferait une copie inutile, et on lirait un tableau déjà libéré si le delete[] était fait avant la copie.
PixelBuffer& PixelBuffer::operator=(const PixelBuffer& other)
{
	if (this == &other)
		return *this;

	int* newArray = new int[other.Size];
	for (std::size_t i = 0; i < other.Size; i++)
		newArray[i] = other.Array[i];

	delete[] Array;
	AllocatedMemory -= Size * sizeof(int);
	Array = newArray;
	Size = other.Size;
	AllocatedMemory += Size * sizeof(int);
	return *this;
}

//Q4
// L'objet déplacé est laissé vide (nullptr, taille 0), pour que son destructeur ne libère pas le tableau qu'il a donné.
PixelBuffer::PixelBuffer(PixelBuffer&& other) noexcept : Array(other.Array), Size(other.Size)
{
	other.Array = nullptr;
	other.Size = 0;
}

PixelBuffer& PixelBuffer::operator=(PixelBuffer&& other) noexcept
{
	if (this == &other)
		return *this;

	delete[] Array;
	AllocatedMemory -= Size * sizeof(int);
	Array = other.Array;
	Size = other.Size;
	other.Array = nullptr;
	other.Size = 0;
	return *this;
}

//Q5
int& PixelBuffer::operator[](std::size_t index)
{
	checkIndex(index);
	return Array[index];
}

const int& PixelBuffer::operator[](std::size_t index) const
{
	checkIndex(index);
	return Array[index];
}

//Q6
// L'opérande de gauche est le flux (cout << image) : une méthode de PixelBuffer s'utiliserait à l'envers (image << cout).
std::ostream& operator<<(std::ostream& os, const PixelBuffer& image)
{
	os << "[";
	for (std::size_t i = 0; i < image.getSize(); i++)
	{
		if (i > 0)
			os << " ";
		os << image[i];
	}
	os << "]";
	return os;
}

//Q16
void PixelBuffer::checkIndex(std::size_t index) const
{
	if (index >= Size)
		throw ImageException(ImageException::ErrorCode::OutOfRange, "indice hors bornes");
}
