#pragma once
#include <string>

class GroceryItem
{
public:
    GroceryItem(const std::string& itemName, int startingQuantity);

    const std::string& getName() const;
    int getQuantity() const;
    bool setQuantity(int newQuantity);

private:
    std::string name;
    int quantity = 0;
};