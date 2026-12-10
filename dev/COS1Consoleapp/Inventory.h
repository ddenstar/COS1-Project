#pragma once

#include "GroceryItem.h"
#include <string>
#include <vector>

class Inventory
{
public:
    bool contains(const std::string& name);
    bool addItem(const GroceryItem& item);

    void displayItems() const;

    bool updateQuantity(
        const std::string& name,
        int newQuantity);

    bool updateExpirationDate(
        const std::string& name,
        const std::string& newDate);

private:
    GroceryItem* findItem(const std::string& name);

    std::vector<GroceryItem> items;
};