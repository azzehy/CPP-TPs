#include "Product.h"
#include<iostream>

using namespace std;

Product::Product(const string& name, double price, int quantity) : Name(name), Price(price), Quantity(quantity) {
	cout << "+ " << GetName() << endl;
}

Product::~Product() {
	cout << "- " << GetName() << endl;
}

string Product::GetName() const { return Name; }

double Product::GetPrice() const { return Price; }

int Product::GetQuantity() const { return Quantity; }

double Product::TotalValue() const { return Price * Quantity; }

bool Product::Sell(int count) {
	if(count <=0 ) return false;
	int afterStock = GetQuantity() - count;
	if (afterStock >= 0) {
		Quantity = Quantity - count;
		return true;
	}
	else {
		return false;
	}
}