#pragma once

#include <string>

class GroceryItem
{
public:
    GroceryItem(const std::string& itemName,
        int startingQuantity,
        const std::string& date = "Unknown");

    const std::string& getName() const;
    int getQuantity() const;
    const std::string& getExpirationDate() const;

    bool setQuantity(int newQuantity);
    void setExpirationDate(const std::string& date);

private:
    std::string name;
    int quantity = 0;
    std::string expirationDate;
};