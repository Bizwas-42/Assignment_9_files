//This is where the member function descriptions go
//Turn this part in as product.cpp
#include "Product.h"

//Set the attributes of an object equal to given data
void Product::setProductAttributes(string t_PLU, string t_Name, int t_Type, double t_Price, int t_Inventory)
{
    PLU=t_PLU;
    name=t_Name;
    type=t_Type;
    price=t_Price;
    inventory=t_Inventory;
}

//Change inventory by adding num
void Product::setInventory(int num)
{
    inventory +=num;
}
//Return the PLU for a given object
string Product::getPLU() const
{
    return PLU;
}
//Return the Name for a given object
string Product::getName() const
{
    return name;
}
//Return the Type for a given object
int Product::getType() const
{
    return type;
}
//Return the Price for a given object
double Product::getPrice() const
{
    return price;
}
//Return the Inventory for a given object
int Product::getInventory() const
{
    return inventory;
}

