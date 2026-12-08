#pragma once
#include <string>

class Product
{
public:
	Product(const std::string& name, double price, int quantity);
	~Product();
	std::string GetName() const;
	double GetPrice() const;
	int GetQuantity() const;
	double TotalValue() const;
	bool Sell(int count);

private:
	std::string Name;
	double Price;
	int Quantity;


};
