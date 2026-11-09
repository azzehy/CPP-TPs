#include "A.h"
#include "B.h"

int main()
{
    //----------------Q3-----------------
    //A t;
    //A z (t);
    //A v = A();
    //A y = t;//A::A(const A&) = Constructeur de recopie de la classe A
    //z = t;//A::operator=(const A&) = Affectation par recopie de la classe A

    // output
    /*
    * A::A() = Constructeur par defaut de la classe A
    * A::A(const A&) = Constructeur de recopie de la classe A
    * A::A() = Constructeur par defaut de la classe A
    * A::A(const A&) = Constructeur de recopie de la classe A
    * A::operator=(const A&) = Affectation par recopie de la classe A
    * A::~A() = Destructeur de la classe A
    * A::~A() = Destructeur de la classe A
    * A::~A() = Destructeur de la classe A
    * A::~A() = Destructeur de la classe A
    */

    //------------------Q4------------------
    A t;
    B u;
    A a(u);//no instance of constructor "A::A" matches the argument list
    t = u;//no operator "=" matches these operands
    // on a fixer le probleme avec friend
    /*
A::A() = Constructeur par defaut de la classe A
B::B() = Constructeur par defaut de la classe B
A::A(const B&) = Construction d'un A a partir d'un B
A::operator=(const B&) = Affectation d'un B a un A
A::~A() = Destructeur de la classe A
B::~B() = Destructeur de la classe B
A::~A() = Destructeur de la classe A
    */





    return 0;
}