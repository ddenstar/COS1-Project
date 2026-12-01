#include "Inventory.h"
#include <iostream>

void Inventory::addItem(const GroceryItem& item)
{
    items.push_back(item);
}

void Inventory::displayItems() const
{
    if (items.empty())
    {
        std::cout << "Your inventory is empty.\n";
        return;
    }

    for (const GroceryItem& item : items)
    {
        std::cout << item.getName() << " | Quantity: " << item.getQuantity() << '\n';
    }
}