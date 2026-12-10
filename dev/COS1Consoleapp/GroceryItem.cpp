#include "GroceryItem.h"

GroceryItem::GroceryItem(const std::string& itemName,
    int startingQuantity,
    const std::string& date)
    : name(itemName), expirationDate(date)
{
    setQuantity(startingQuantity);
}

const std::string& GroceryItem::getName() const
{
    return name;
}

int GroceryItem::getQuantity() const
{
    return quantity;
}

const std::string& GroceryItem::getExpirationDate() const
{
    return expirationDate;
}

bool GroceryItem::setQuantity(int newQuantity)
{
    if (newQuantity < 0)
    {
        return false;
    }

    quantity = newQuantity;
    return true;
}

// Update the expiration date.
void GroceryItem::setExpirationDate(const std::string& date)
{
    expirationDate = date;
}