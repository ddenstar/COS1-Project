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

bool Inventory::contains(const std::string& name) const
{
    return findItemIndex(name) != items.size();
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

std::size_t Inventory::findItemIndex(
    const std::string& name) const
{
    const std::string target = lowercase(name);

    for (std::size_t i = 0; i < items.size(); ++i)
    {
        if (lowercase(items[i].getName()) == target)
        {
            return i;
        }
    }

    // Return the size if the grocery isn't found.
    return items.size();
}

bool Inventory::updateQuantity(
    const std::string& name,
    int newQuantity)
{
    const std::size_t index = findItemIndex(name);

    if (index == items.size())
    {
        return false;
    }

    return items[index].setQuantity(newQuantity);
}

bool Inventory::updateExpirationDate(
    const std::string& name,
    const std::string& newDate)
{
    const std::size_t index = findItemIndex(name);

    if (index == items.size())
    {
        return false;
    }

    items[index].setExpirationDate(newDate);
    return true;
}