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

    // Display all groceries and their expiration dates.
    for (const GroceryItem& item : items)
    {
        std::cout << item.getName()
            << " | Quantity: " << item.getQuantity()
            << " | Expires: " << item.getExpirationDate()
            << '\n';
    }
}

GroceryItem* Inventory::findItem(const std::string& name)
{
    // Find the original grocery so we can update it.
    for (GroceryItem& item : items)
    {
        if (item.getName() == name)
        {
            return &item;
        }
    }

    return nullptr;
}

bool Inventory::updateQuantity(
    const std::string& name, int newQuantity)
{
    GroceryItem* item = findItem(name);

    return item != nullptr && item->setQuantity(newQuantity);
}

bool Inventory::updateExpirationDate(
    const std::string& name,
    const std::string& newDate)
{
    GroceryItem* item = findItem(name);

    if (item == nullptr)
    {
        return false;
    }

    item->setExpirationDate(newDate);
    return true;
}