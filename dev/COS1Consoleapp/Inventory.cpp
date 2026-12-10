#include "Inventory.h"
#include <cctype>
#include <iostream>

// Convert names to lowercase when comparing groceries.
static std::string lowercase(std::string name)
{
    for (char& letter : name)
    {
        letter = static_cast<char>(
            std::tolower(static_cast<unsigned char>(letter)));
    }

    return name;
}

bool Inventory::contains(const std::string& name)
{
    return findItem(name) != nullptr;
}

bool Inventory::addItem(const GroceryItem& item)
{
    // Prevent duplicate groceries.
    if (contains(item.getName()))
    {
        return false;
    }

    items.push_back(item);
    return true;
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

        // Check if the grocery is running low.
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
    const std::string target = lowercase(name);

    for (GroceryItem& item : items)
    {
        if (lowercase(item.getName()) == target)
        {
            return &item;
        }
    }

    return nullptr;
}

bool Inventory::updateQuantity(
    const std::string& name,
    int newQuantity)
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