#pragma once
#include <vector>
#include "GroceryItem.h"

class Inventory
{
public:
    void addItem(const GroceryItem& item);
    void displayItems() const;

private:
    std::vector<GroceryItem> items;
};