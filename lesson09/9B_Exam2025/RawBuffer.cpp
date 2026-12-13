#include "RawBuffer.h"
#include<stdexcept>

using namespace std;
size_t RawBuffer::AllocatedMemory = 0;

// the {} sets everything to 0 to avoid negative value when Get(0)
RawBuffer::RawBuffer(size_t size) : Array(new int[size] {}), Size(size) {
	AllocatedMemory += Size * sizeof(int);
}

RawBuffer::~RawBuffer() {
	delete[] Array;
	AllocatedMemory -= Size * sizeof(int);
}

RawBuffer::RawBuffer(const RawBuffer& other) : Array(new int[other.Size]), Size(other.Size) {
	for (size_t i = 0; i < Size; i++)
	{
		Array[i] = other.Array[i];
	}
	AllocatedMemory += other.Size * sizeof(int);
}

RawBuffer& RawBuffer::operator=(const RawBuffer& other) {
	if (this == &other) return *this;
	int* newArray = new int[other.Size];
	for (size_t i = 0; i < other.Size; i++) {
		newArray[i] = other.Array[i];
	}
	delete[] Array;
	Array = newArray;
	if (other.Size > Size)
		AllocatedMemory += (other.Size - Size) * sizeof(int);
	else
		AllocatedMemory -= (Size - other.Size) * sizeof(int);
	Size = other.Size;
	return *this;
}

//moving is faster than copying because there are no loops to copy value from object to another and because we get the memory address directly to own it and there is no new because allocating memo is slow
RawBuffer::RawBuffer(RawBuffer&& other) noexcept : Array(other.Array), Size(other.Size) {
	other.Array = nullptr;
	other.Size = 0;
	//AllocatedMemory += Size * sizeof(int);// no memory allocated: the array only changes owner
}

RawBuffer& RawBuffer::operator=(RawBuffer&& other) noexcept {
	if (this == &other) return *this;

	delete[] Array;
	AllocatedMemory -= (Size) * sizeof(int);
	Array = other.Array;
	Size = other.Size;

	other.Array = nullptr;
	other.Size = 0;

	return *this;
}

void RawBuffer::CheckIndex(size_t index) const {
	// >= and not "> Size - 1": with Size = 0, a size_t can't be -1, it becomes a huge number
	if (index >= Size) throw std::out_of_range("Index out of range");
}

size_t RawBuffer::GetSize() const { return Size; }
int RawBuffer::Get(size_t index) const {
	CheckIndex(index);
	return Array[index];
}
void RawBuffer::Set(size_t index, int value) {
	CheckIndex(index);
	Array[index] = value;
}
size_t RawBuffer::GetAllocatedMemory() { return AllocatedMemory; }


int& RawBuffer::operator[](std::size_t i) {
	CheckIndex(i);
	return Array[i];
}              // box[0] = 5;  (read and write)
const int& RawBuffer::operator[](std::size_t i) const {
	CheckIndex(i);
	return Array[i];
}  // for a const object: read only