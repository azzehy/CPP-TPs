#pragma once

class Scores
{
public:
	Scores();
	~Scores();
	void Add(double value);
	int GetSize() const;
	double Get(int index) const;
	double Average() const;
	static int GetCount();
	void GetValues() const;

private:
	double* Values;
	int Size;
	static int Count;
};
