#pragma once
#include "Inventory.h"
#include "sqlite3.h"
#include <string>

class InventoryApp
{
public:
    void run(sqlite3* database);

private:
    Inventory inventory;

    void displayMenu() const;
    std::string getGroceryName();

    void loadGroceries(sqlite3* db);
    void addGrocery(sqlite3* db);
    void updateGrocery(sqlite3* db);
    void updateExpirationDate(sqlite3* db);
};