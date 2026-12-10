// lesson05.cpp : Defines the entry point for the application.
//

#include "lesson05.h"
#include "Calculator.h"
#include<stdexcept>

using namespace std;

int main()
{
    
    
    //Calculator a(20), b(30), c(a), d, e, f;
    //cout << "c = " << c << ", d = " << d << endl;

    //c = a + b;  d = a - b;  e = a * b;  f = b / a;
    //cout << c << " " << d << " " << e << " " << f << endl;

    //c += a;  d -= a;  e *= b;  f /= a;
    //cout << c << " " << d << " " << e << " " << f << endl;

    //cout << "a = " << a << ", b = " << b << endl;
    Calculator a(20), b(4), c(0), d, e;

    try {
        cout << "a = " << a << ", b = " << b << ", c = " << c << endl;
        
        d = a / b;
        cout << d << endl;

        e = a / c;

    }
    catch (const std::exception& e) {
        cout << "error: " << e.what() << endl;
    }

    cout << "a is still " << a << endl;
    return 0;
}