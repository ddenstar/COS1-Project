#pragma once

#include "Inventory.h"
#include <string>

class InventoryApp
{
public:
    void run();

private:
    Inventory inventory;

    void displayMenu() const;
    std::string getGroceryName();

    void addGrocery();
    void updateGrocery();
    void updateExpirationDate();
};