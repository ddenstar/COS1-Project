#pragma once
#include <vector>
#include "GroceryItem.h"

class Inventory
{
public:
    void addItem(const GroceryItem& item);
    bool updateQuantity(const std::string& name, int newQuantity);
    void displayItems() const;

private:
    std::vector<GroceryItem> items;
};