#pragma once

#include "GroceryItem.h"
#include <cstddef>
#include <string>
#include <vector>

class Inventory
{
public:
    bool contains(const std::string& name) const;
    bool addItem(const GroceryItem& item);

    void displayItems() const;

    bool updateQuantity(
        const std::string& name,
        int newQuantity);

    bool updateExpirationDate(
        const std::string& name,
        const std::string& newDate);

private:
    // Find the position of a grocery in the inventory.
    std::size_t findItemIndex(const std::string& name) const;

    std::vector<GroceryItem> items;
};