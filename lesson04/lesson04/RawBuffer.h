#pragma once
#include<cstddef>

class RawBuffer
{
public:
	RawBuffer(std::size_t size);
	~RawBuffer();

	//copy
	RawBuffer(const RawBuffer& other);
	RawBuffer& operator=(const RawBuffer& other);
	//move
	RawBuffer(RawBuffer&& other) noexcept;
	RawBuffer& operator=(RawBuffer&& other) noexcept;

	std::size_t GetSize() const;
	int Get(size_t index) const;
	void Set(size_t index, int value);
	static std::size_t GetAllocatedMemory();

	int& operator[](std::size_t i);// box[0] = 5;  (read and write)
	const int& operator[](std::size_t i) const;  // for a const object: read only

private:
	int* Array;
	std::size_t Size;
	static std::size_t AllocatedMemory;
	void CheckIndex(std::size_t index) const;
};

