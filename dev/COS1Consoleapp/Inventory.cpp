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
bool Inventory::updateQuantity(const std::string& name, int newQuantity)
{
    for (GroceryItem& item : items)
    {
        if (item.getName() == name)
        {
            return item.setQuantity(newQuantity);
        }
    }

    return false;
}