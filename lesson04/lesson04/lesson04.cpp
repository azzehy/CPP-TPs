// lesson04.cpp : Defines the entry point for the application.
//

#include "lesson04.h"
#include "RawBuffer.h"
#include<iostream>
#include<utility>

using namespace std;

RawBuffer MakeBuffer(size_t size, int first)
{
    RawBuffer tmp(size);
    tmp.Set(0, first);
    return tmp;
}

void PrintBuffer(const RawBuffer& buffer)
{
    for (size_t i = 0; i < buffer.GetSize(); i++)
        cout << buffer[i] << " ";
    cout << endl;
}

int main()
{
    //// lesson 4A about the copy constructor and copy assignement
    //cout << "start: " << RawBuffer::GetAllocatedMemory() << endl;
    //{
    //    RawBuffer a(10);
    //    a.Set(0, 42);
    //    cout << "a: " << RawBuffer::GetAllocatedMemory() << endl;
    //    {
    //        RawBuffer b = a;
    //        b.Set(0, 7);
    //        cout << a.Get(0) << " " << b.Get(0) << endl;
    //        cout << "a and b: " << RawBuffer::GetAllocatedMemory() << endl;
    //    }
    //    cout << "b is dead: " << RawBuffer::GetAllocatedMemory() << endl;

    //    RawBuffer c(3);
    //    c = a;
    //    c.Set(0, 99);
    //    cout << a.Get(0) << " " << c.Get(0) << " " << c.GetSize() << endl;
    //    cout << "a and c: " << RawBuffer::GetAllocatedMemory() << endl;

    //    c = c;
    //    cout << c.Get(0) << " " << RawBuffer::GetAllocatedMemory() << endl;
    //}
    //cout << "end: " << RawBuffer::GetAllocatedMemory() << endl;



    //// lesson 4B about the move constructor and move assignement
    //{
    //    RawBuffer a(10);
    //    a.Set(0, 42);

    //    RawBuffer b = std::move(a);
    //    cout << b.Get(0) << " " << b.GetSize() << " " << a.GetSize() << endl;
    //    cout << "memory: " << RawBuffer::GetAllocatedMemory() << endl;

    //    RawBuffer c(3);
    //    c = std::move(b);
    //    cout << c.Get(0) << " " << c.GetSize() << " " << b.GetSize() << endl;
    //    cout << "memory: " << RawBuffer::GetAllocatedMemory() << endl;

    //    c = MakeBuffer(5, 7);
    //    cout << c.Get(0) << " " << c.GetSize() << endl;
    //    cout << "memory: " << RawBuffer::GetAllocatedMemory() << endl;
    //}
    //cout << "end: " << RawBuffer::GetAllocatedMemory() << endl;

    //// lesson 5B and if we remove the const either from the print function or the operator method it will give an error because we will be trying to modify something that cant be modiyed
    //RawBuffer r(3);
    //r[0] = 5;
    //r[2] = r[0] * 2;
    //PrintBuffer(r);     // 5 0 10

    // lesson 6B
        RawBuffer a(3);
        a.Set(0, 42);

        a.Set(1, 15);

        cout << "a in 0: " << a.Get(0) << ", a in 1: " << a.Get(1) << endl;
        try {
            cout << "test of bad access" << endl;
            a[0] = 9;
            cout << "a in 0: " << a.Get(0) << ", a in 1: " << a.Get(1) << endl;

            cout <<a.Get(3);
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << endl;
        }

    return 0;
}
