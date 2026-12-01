#include "GroceryItem.h"

GroceryItem::GroceryItem(const std::string& itemName, int startingQuantity)
    : name(itemName)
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

bool GroceryItem::setQuantity(int newQuantity)
{
    if (newQuantity < 0)
    {
        return false;
    }

    quantity = newQuantity;
    return true;
}