#include "InventoryApp.h"
#include "Input.h"

#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>

using Statement = std::unique_ptr<
    sqlite3_stmt, decltype(&sqlite3_finalize)>;

// Check for database errors.
static void check(sqlite3* db, int result)
{
    if (result != SQLITE_OK)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }
}

static Statement prepare(sqlite3* db, const char* sql)
{
    sqlite3_stmt* raw = nullptr;

    check(db, sqlite3_prepare_v2(
        db, sql, -1, &raw, nullptr));

    return Statement(raw, sqlite3_finalize);
}

static void save(sqlite3* db, sqlite3_stmt* stmt)
{
    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }

    if (sqlite3_changes(db) != 1)
    {
        throw std::runtime_error("Grocery was not saved.");
    }
}

// Load saved groceries when the program starts.
void InventoryApp::loadGroceries(sqlite3* db)
{
    auto stmt = prepare(db,
        "SELECT name, quantity, expiration_date "
        "FROM Groceries ORDER BY id");

    int result;

    while ((result = sqlite3_step(stmt.get())) == SQLITE_ROW)
    {
        const auto* name = sqlite3_column_text(stmt.get(), 0);

        int quantity = sqlite3_column_int(stmt.get(), 1);

        const auto* date = sqlite3_column_text(stmt.get(), 2);

        if (!name || !date)
        {
            throw std::runtime_error("Cannot read grocery.");
        }

        inventory.addItem(GroceryItem(
            reinterpret_cast<const char*>(name),
            quantity,
            reinterpret_cast<const char*>(date)));
    }

    if (result != SQLITE_DONE)
    {
        throw std::runtime_error(sqlite3_errmsg(db));
    }
}

static std::string readExpirationDate()
{
    const int year = Input::GetNumber(
        "Expiration year (YYYY): ", 1000, 9999);

    const int month = Input::GetNumber(
        "Month (1-12): ", 1, 12);

    int days[] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };

    // Check if it's a leap year.
    const bool leapYear =
        year % 400 == 0 ||
        (year % 4 == 0 && year % 100 != 0);

    if (leapYear)
    {
        days[1] = 29;
    }

    const int lastDay = days[month - 1];

    const int day = Input::GetNumber(
        "Day (1-" + std::to_string(lastDay) + "): ",
        1, lastDay);

    return std::to_string(month) + "/" +
        std::to_string(day) + "/" +
        std::to_string(year);
}

// Check if the grocery exists before updating it.
static bool canUpdate(
    const Inventory& inventory,
    const std::string& name)
{
    if (name.empty())
    {
        return false;
    }

    if (!inventory.contains(name))
    {
        std::cout << "No grocery named " << name
            << " was found. Use option 1 to add it.\n";

        return false;
    }

    return true;
}

void InventoryApp::displayMenu() const
{
    std::cout << "\n=== Grocery Inventory Tracker ===\n"
        << "1. Add grocery\n"
        << "2. View inventory\n"
        << "3. Exit\n"
        << "4. Update quantity\n"
        << "5. Update expiration date\n";
}

std::string InventoryApp::getGroceryName()
{
    std::string name;

    std::cout << "Grocery name (example: brown rice): ";

    if (!std::getline(std::cin, name))
    {
        throw std::runtime_error("Input stream closed.");
    }

    const auto first = name.find_first_not_of(" \t");

    if (first == std::string::npos)
    {
        std::cout << "Please enter an item name.\n";
        return "";
    }

    // Remove extra spaces around the grocery name.
    const auto last = name.find_last_not_of(" \t");

    return name.substr(first, last - first + 1);
}

void InventoryApp::addGrocery(sqlite3* db)
{
    const auto name = getGroceryName();

    if (name.empty())
    {
        return;
    }

    if (inventory.contains(name))
    {
        std::cout << "Already in inventory. "
            << "Use 4 for quantity or 5 for expiration date.\n";

        return;
    }

    int quantity = Input::GetNumber(
        "Enter the starting quantity (1 or more): ",
        1, std::numeric_limits<int>::max());

    const auto date = readExpirationDate();

    // Save the new grocery to SQLite.
    auto stmt = prepare(db,
        "INSERT INTO Groceries "
        "(name, quantity, expiration_date) "
        "VALUES (?, ?, ?)");

    check(db, sqlite3_bind_text(
        stmt.get(), 1, name.c_str(),
        -1, SQLITE_TRANSIENT));

    check(db, sqlite3_bind_int(
        stmt.get(), 2, quantity));

    check(db, sqlite3_bind_text(
        stmt.get(), 3, date.c_str(),
        -1, SQLITE_TRANSIENT));

    save(db, stmt.get());

    inventory.addItem(GroceryItem(name, quantity, date));

    std::cout << "Added " << name
        << " to the database.\n";
}

void InventoryApp::updateGrocery(sqlite3* db)
{
    const auto name = getGroceryName();

    if (!canUpdate(inventory, name))
    {
        return;
    }

    int quantity = Input::GetNumber(
        "Enter the new total quantity (0 or more): ",
        0, std::numeric_limits<int>::max());

    // Update the quantity in the database.
    auto stmt = prepare(db,
        "UPDATE Groceries SET quantity = ? WHERE name = ?");

    check(db, sqlite3_bind_int(
        stmt.get(), 1, quantity));

    check(db, sqlite3_bind_text(
        stmt.get(), 2, name.c_str(),
        -1, SQLITE_TRANSIENT));

    save(db, stmt.get());

    inventory.updateQuantity(name, quantity);

    std::cout << "Updated " << name
        << " to " << quantity << ".\n";
}

void InventoryApp::updateExpirationDate(sqlite3* db)
{
    const auto name = getGroceryName();

    if (!canUpdate(inventory, name))
    {
        return;
    }

    const auto date = readExpirationDate();

    // Save the new expiration date.
    auto stmt = prepare(db,
        "UPDATE Groceries SET expiration_date = ? "
        "WHERE name = ?");

    check(db, sqlite3_bind_text(
        stmt.get(), 1, date.c_str(),
        -1, SQLITE_TRANSIENT));

    check(db, sqlite3_bind_text(
        stmt.get(), 2, name.c_str(),
        -1, SQLITE_TRANSIENT));

    save(db, stmt.get());

    inventory.updateExpirationDate(name, date);

    std::cout << "Updated " << name
        << " expiration date to " << date << ".\n";
}

void InventoryApp::run(sqlite3* db)
{
    loadGroceries(db);

    while (true)
    {
        displayMenu();

        const int choice = Input::GetNumber(
            "Choose an option (1-5): ", 1, 5);

        switch (choice)
        {
        case 1:
            addGrocery(db);
            break;

        case 2:
            std::cout << "\n--- Current inventory ---\n";

            inventory.displayItems();

            std::cout << "-------------------------\n";
            break;

        case 3:
            std::cout << "Goodbye!\n";
            return;

        case 4:
            updateGrocery(db);
            break;

        case 5:
            updateExpirationDate(db);
            break;
        }
    }
}