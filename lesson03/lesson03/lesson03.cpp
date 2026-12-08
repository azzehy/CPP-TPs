// lesson03.cpp : Defines the entry point for the application.
//

#include "lesson03.h"
#include "Scores.h"
#include<iostream>

using namespace std;

void PrintScores(const Scores& m) {
    cout << "[ ";
    for (int i = 0; i < m.GetSize(); i++)
    {
        cout << m.Get(i);

        if (i < m.GetSize() - 1) {
            cout << ", ";
        }
    }
    cout << " ]" << " average " << m.Average() << endl;
}

int main()
{
    cout << "alive: " << Scores::GetCount() << endl;
    Scores math;
    PrintScores(math);
    math.Add(12);
    math.Add(15.5);
    math.Add(8.5);
    PrintScores(math);

    Scores* physics = new Scores();
    physics->Add(10);
    PrintScores(*physics);
    cout << "alive: " << Scores::GetCount() << endl;
    delete physics;
    cout << "alive: " << Scores::GetCount() << endl;

    //Scores copy = math;//this crashed because our class doesnt support construction by copiying
    return 0;
}
