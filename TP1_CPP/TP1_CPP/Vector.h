#pragma once

class Vector
{
private:
    unsigned int Size;   // nombre d'éléments actuellement dans le vecteur
    double* Vec;         // pointeur vers le tableau de doubles
public:
    Vector();
    Vector(const double* v, unsigned int size);
    Vector(const Vector& v);
    ~Vector();
    //TP2---------------------------------
    //Q1
    Vector(Vector&& v);
    //Q2
    Vector& operator=(const Vector& v);
    Vector& operator=(Vector&& v);
    //Q3
    void Reserve(unsigned int size);

    //-----------------------------------
    unsigned int GetSize() const;
    const double* GetVector() const;

    void AddData(double v);
    void AddVector(const double* v, unsigned int size);
    void ReplaceVector(const double* v, unsigned int size);
};