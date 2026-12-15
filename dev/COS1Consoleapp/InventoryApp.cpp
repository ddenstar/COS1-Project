#include "InventoryApp.h"
#include "Input.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

static std::string readExpirationDate()
{
    const int year = Input::GetNumber(
        "Expiration year (YYYY): ", 1000, 9999);

    const int month = Input::GetNumber(
        "Month (1-12): ", 1, 12);

    int days[] = { 31, 28, 31, 30, 31, 30,
                   31, 31, 30, 31, 30, 31 };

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

void InventoryApp::addGrocery()
{
    const std::string name = getGroceryName();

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

    const int quantity = Input::GetNumber(
        "Enter the starting quantity (1 or more): ",
        1, std::numeric_limits<int>::max());

    const std::string expirationDate = readExpirationDate();

    GroceryItem item(name, quantity, expirationDate);

    if (inventory.addItem(item))
    {
        std::cout << "Added " << name << ".\n";
    }
}

void InventoryApp::updateGrocery()
{
    const std::string name = getGroceryName();

    if (!canUpdate(inventory, name))
    {
        return;
    }

    const int quantity = Input::GetNumber(
        "Enter the new total quantity (0 or more): ",
        0, std::numeric_limits<int>::max());

    if (inventory.updateQuantity(name, quantity))
    {
        std::cout << "Updated " << name
            << " to " << quantity << ".\n";
    }
}

void InventoryApp::updateExpirationDate()
{
    const std::string name = getGroceryName();

    if (!canUpdate(inventory, name))
    {
        return;
    }

    const std::string newDate = readExpirationDate();

    if (inventory.updateExpirationDate(name, newDate))
    {
        std::cout << "Updated " << name
            << " expiration date to "
            << newDate << ".\n";
    }
}

void InventoryApp::run()
{
    try
    {
        while (true)
        {
            displayMenu();

            const int choice = Input::GetNumber(
                "Choose an option (1-5): ", 1, 5);

            switch (choice)
            {
            case 1:
                addGrocery();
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
                updateGrocery();
                break;

            case 5:
                updateExpirationDate();
                break;
            }
        }
    }
    catch (const std::runtime_error&)
    {
        return;
    }
}