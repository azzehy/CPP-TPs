// lesson02.cpp : Defines the entry point for the application.
//

#include "lesson02.h"
#include "Product.h"
#include<iostream>

using namespace std;

void PrintProduct(const Product& p) {
    cout << p.GetName() << ": " << p.GetQuantity() << " x " << p.GetPrice() << " = " << p.TotalValue() << endl;
}

int main()
{
    Product pen("Pen", 1.5, 10);
    PrintProduct(pen);
    {
        Product book("Book", 20, 2);
        PrintProduct(book);
    }
    pen.Sell(4);
    PrintProduct(pen);
    if (!pen.Sell(100))
        cout << "not enough stock" << endl;
    return 0;
}


//output
//+Pen
//Pen : 1.5 x 10 = 15
//+ Book
//Book : 20 x 2 = 40
//- Book
//Pen : 1.5 x 6 = 9
//not enough stock
//- Pen

//question 1:- Book appears before the end of the progream because it is defined between {} so its life span is between {}
// 
// i have the errors but dont understand them
//question 2:'std::string Product::GetName(void)': cannot convert 'this' pointer from 'const Product' to 'Product &' 
// and built-in operator '<<' cannot be applied to an operand of type 'std::ostream' 
// and the object has type qualifiers that are not compatible with the member function "Product::GetName"
//Question 2, the error you didn't understand:
//
//p is a const Product&, so you promised not to modify it.
//Without const at the end, GetName() doesn't promise to leave the object alone, so the compiler refuses to call it on p.
//this is the object you call the method on. "Cannot convert const Product to Product &" means "this object is read-only, but this method might modify it".