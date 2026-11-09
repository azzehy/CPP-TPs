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
    
};