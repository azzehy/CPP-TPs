#pragma once

#include <iosfwd>

class Vector
{
public:
	// TP2 Version Prof
	Vector();
	Vector(const Vector& v);
	Vector(Vector&& v);
	Vector(const double* tab, unsigned int size);
	~Vector();
	Vector& operator=(const Vector& v);
	Vector& operator=(Vector&& v);
	inline const double* GetVector() const { return(Vec); }
	inline unsigned int GetSize() const { return(Size); }
	void AddData(double d);
	void AddVector(const double* v, unsigned int size);
	void ReplaceVector(const double* v, unsigned int size);
	void Reserve(unsigned int size);
	inline double& operator[](unsigned int i) { return(Vec[i]); }
	inline double operator[](unsigned int i) const { return(Vec[i]); }
	void Homothecy(double h);
	double Norm();
	static double EuclideanDistance(const Vector& v1, const Vector& v2);
	
	// TP3
	Vector& operator+=(const Vector& v);
	Vector& operator-=(const Vector& v);
	Vector& operator*=(double d);;

	Vector operator-() const;
	Vector operator/(double d) const;


private:
	double* Vec;
	unsigned int Size;
};

//Classe Vector et opérateurs mathématiques
Vector operator+(Vector v1, const Vector& v2);
Vector operator-(Vector v1, const Vector& v2);
double operator*(const Vector& v1, const Vector& v2);
bool operator==(const Vector& v1, const Vector& v2);
bool operator!=(const Vector& v1, const Vector& v2);

//Entrées-sorties : les flots
std::ostream& operator<<(std::ostream& os, const Vector& v);
std::istream& operator>>(std::istream& is, Vector& v);