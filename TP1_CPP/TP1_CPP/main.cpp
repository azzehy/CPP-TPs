#include "Vector.h"
#include <cstdio>
#include<iostream>
using namespace std;

#define DebugVector(v) { printf(#v "="); PrintVector(v); }

void PrintVector(const Vector& v)
{
    printf("[");
    for (unsigned int i = 0; i < v.GetSize(); ++i)
    {
        if (i != 0) printf(", ");
        printf("%.2f", v.GetVector()[i]);
    }
    printf("]\n");
}

int main()
{
    //double tab1[5] = { 1.0, 2.0, 3.0, 4.0, 5.0 };
    //double tab2[3] = { 6.0, 7.0, 8.0 };
    //double tab3[2] = { 9.0, 10.0 };
    //---------------- 1.2 ---------------
    //Vector v1(tab1, 5);
    //Vector v2;
    //v2.AddVector(tab2, 3);
    //DebugVector(v1);
    //DebugVector(v2);


    //Vector v3(v1);
    //v1.AddData(11);
    //v2.ReplaceVector(tab3, 2);
    //DebugVector(v1);
    //DebugVector(v2);
    //DebugVector(v3);
 
    //---------------- 1.3 ---------------

    //Vector* v1 = new Vector(tab1, 5);
    //Vector* v2 = new Vector();

    //v2->AddVector(tab2, 3);
    //DebugVector(*v1);
    //DebugVector(*v2);


    //Vector* v3 = new Vector(*v1);

    //v1->AddData(11);
    //v2->ReplaceVector(tab3, 2);
    //DebugVector(*v1);
    //DebugVector(*v2);
    //DebugVector(*v3);

    //delete(v1);
    //delete(v2);
    //delete(v3);


    //---------------- 1.3.a ---------------

    //Vector* tabVec = new Vector[10];

    //for (unsigned int i = 0; i < 10; ++i)
    //    tabVec[i].AddData(i * 1.0);

    //DebugVector(tabVec[3]);

    //delete[] tabVec;


    //---------------- 1.3.b ---------------

    //Vector* tabPtr[10];                       // 10 pointeurs, pas encore d'objets

    //for (unsigned int i = 0; i < 10; ++i)
    //{
    //    double init[10];
    //    for (unsigned int j = 0; j <= i; ++j)
    //        init[j] = i * 10.0 + j;           // le vecteur i aura i+1 elements

    //    tabPtr[i] = new Vector(init, i + 1);  // constructeur a parametres
    //}

    //for (unsigned int i = 0; i < 10; ++i)
    //    DebugVector(*tabPtr[i]);

    //for (unsigned int i = 0; i < 10; ++i)
    //    delete tabPtr[i];                     // delete SANS crochets

    //#############################################################################################

    // --------------TP2----------------
    // **********************Q1*************************
    //double tab[3] = { 1.0, 2.0, 3.0 };
    //Vector v1(tab, 3);
    //Vector v2(std::move(v1));       // #include <utility>

    //cout << "v2 : " << v2.GetSize() << " elements" << endl;   // 3
    //cout << "v1 : " << v1.GetSize() << " elements" << endl;   // 0





    //***************************Q2**********************
    double tab1[3] = { 1.0, 2.0, 3.0 };
    double tab2[2] = { 8.0, 9.0 };

    Vector v1(tab1, 3);
    Vector v2(tab2, 2);
    Vector v3;

    v3 = v1;                  // affectation par recopie
    v3 = std::move(v2);       // affectation par deplacement
    v3 = v3;                  // ne doit rien casser


    return 0;
}