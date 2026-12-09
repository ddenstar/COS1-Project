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

    constexpr int lowStockThreshold = 3;

    for (const GroceryItem& item : items)
    {
        const int quantity = item.getQuantity();

        std::cout << item.getName()
            << " | Quantity: " << quantity
            << " | Expires: " << item.getExpirationDate();

        // Check zero first since it also falls below the threshold.
        if (quantity == 0)
        {
            std::cout << " | OUT OF STOCK";
        }
        else if (quantity <= lowStockThreshold)
        {
            std::cout << " | LOW STOCK";
        }

        std::cout << '\n';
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