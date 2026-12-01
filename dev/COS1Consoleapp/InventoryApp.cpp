#include "InventoryApp.h"
#include <iostream>
#include <sstream>
#include <string>

void InventoryApp::run()
{

    std::string choice;

    while (true)
    {
        std::cout << "\n1. Add grocery\n2. View inventory\n3. Exit\n";
        std::cout << "Choose an option: ";

        if (!std::getline(std::cin, choice) || choice == "3")
            return;

        if (choice == "2")
        {
            inventory.displayItems();
            continue;
        }

        if (choice != "1")
        {
            std::cout << "Please choose 1, 2, or 3.\n";
            continue;
        }

        std::string name;
        std::cout << "Enter a grocery item: ";
        if (!std::getline(std::cin, name))
            return;

        if (name.find_first_not_of(" \t") == std::string::npos)
        {
            std::cout << "Please enter an item name.\n";
            continue;
        }

        std::string quantityText;
        std::cout << "Enter quantity: ";
        if (!std::getline(std::cin, quantityText))
            return;

        std::istringstream input(quantityText);
        int quantity = 0;
        char extra;
        if (!(input >> quantity) || quantity < 1 || (input >> extra))
        {
            std::cout << "Please enter a positive whole number.\n";
            continue;
        }

        GroceryItem item(name, quantity);
        inventory.addItem(item);
        std::cout << "Added " << item.getName() << ".\n";
    }
}