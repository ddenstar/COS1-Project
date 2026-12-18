#include "InventoryApp.h"
#include <iostream>
#include <stdexcept>

int main()
{
    sqlite3* db = nullptr;

    // Open or create the inventory database.
    if (sqlite3_open("Inventory.db", &db) != SQLITE_OK)
    {
        std::cerr << "Cannot open database: "
            << sqlite3_errmsg(db) << '\n';

        sqlite3_close(db);
        return 1;
    }

    std::cout << "Database connected successfully!\n";

    // Create the groceries table if needed.
    const char* sql =
        "CREATE TABLE IF NOT EXISTS Groceries ("
        "id INTEGER PRIMARY KEY, "
        "name TEXT NOT NULL COLLATE NOCASE UNIQUE, "
        "quantity INTEGER NOT NULL CHECK (quantity >= 0), "
        "expiration_date TEXT NOT NULL);";

    if (sqlite3_exec(db, sql, nullptr, nullptr, nullptr)
        != SQLITE_OK)
    {
        std::cerr << sqlite3_errmsg(db) << '\n';

        sqlite3_close(db);
        return 1;
    }

    std::cout << "Groceries table ready!\n";

    int status = 0;

    try
    {
        InventoryApp app;
        app.run(db);
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        status = 1;
    }

    // Close the database when finished.
    sqlite3_close(db);

    return status;
}