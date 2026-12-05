#include "InventoryApp.h"
#include "Input.h"

#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

void InventoryApp::run()
{
    try
    {
        while (true)
        {
            std::cout << "\n1. Add grocery\n"
                << "2. View inventory\n"
                << "3. Exit\n"
                << "4. Update quantity\n";

            const int choice = Input::GetNumber("Choose an option (1-4): ", 1, 4);

            if (choice == 3)
            {
                return;
            }

            if (choice == 2)
            {
                inventory.displayItems();
                continue;
            }

            std::string name;
            std::cout << "Enter a grocery item: ";

            if (!std::getline(std::cin, name))
            {
                return;
            }

            if (name.find_first_not_of(" \t") == std::string::npos)
            {
                std::cout << "Please enter an item name.\n";
                continue;
            }

            const int maxQuantity = std::numeric_limits<int>::max();

            if (choice == 4)
            {
                const int quantity = Input::GetNumber(
                    "Enter the new total quantity (0 or more): ", 0, maxQuantity);

                if (inventory.updateQuantity(name, quantity))
                {
                    std::cout << "Updated " << name << " to " << quantity << ".\n";
                }
                else
                {
                    std::cout << "No grocery named " << name << " was found.\n";
                }

                continue;
            }

            // Option 1 adds a new grocery with a starting quantity of at least 1.
            const int quantity = Input::GetNumber(
                "Enter the starting quantity (1 or more): ", 1, maxQuantity);

            GroceryItem item(name, quantity);
            inventory.addItem(item);
            std::cout << "Added " << item.getName() << ".\n";
        }
    }
    catch (const std::runtime_error&)
    {
        // GetNumber signals that the input stream has closed.
        return;
    }
}