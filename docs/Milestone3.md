# Milestone 3 – Grocery Inventory Tracker

Dennis Osagiede

## Features added

I added expiration dates so I can see when each grocery expires. Option 5 lets me
correct an expiration date without changing the quantity. When I view my
inventory, items with 1–3 units show LOW STOCK, and items with 0 units show
OUT OF STOCK. Restocking an item above 3 clears the warning.

I also fixed a problem where I could add the same grocery more than once.
The tracker now recognizes `eggs`, `Eggs`, and `EGGS` as the same item. It
checks the name before asking for a quantity or expiration date.

## Refactoring and system design

I split the menu code into smaller functions in `InventoryApp`. The `run()`
function reads my menu choice and calls the function for that action. This made
it easier to add option 5 because I could put the date-editing steps together
in `updateExpirationDate()`.

`GroceryItem` stores the name, quantity, and expiration date for one grocery.
`Inventory` manages the collection. Its `findItem()` function returns a pointer
to the matching grocery in the vector. Both update options use that pointer
to change the stored item. Sharing the search also means that capitalization
works the same way when I add an item, update its quantity, or edit its date.

## Input validation

I reused `Input::GetNumber()` for the new date prompts. It reads the whole line
and uses `std::stoi` to track how many characters were converted. That lets the
program reject an entry like `2abc` even though it starts with a valid number.

Both adding and editing a date use the same `readExpirationDate()` function.
It checks that the month is between 1 and 12, then uses the month and year
to determine the last valid day, including February 29 in a leap year.

## Tests I ran in Visual Studio

| What I tried | What happened |
|---|---|
| Entered `25` for the month, then `12` | The program asked for a month from 1 to 12 and let me continue with December. |
| Changed the expiration date for eggs from 12/30/2026 to 12/28/2026 | The inventory showed the new date and kept the quantity at 4. |
| Added `eggs`, then tried `EGGS`, `Eggs`, and `eggs` again | Each duplicate was rejected. The inventory still had one entry with quantity 6. |
| Changed the quantity to 2, then used `EGGS` to restock it to 4 | LOW STOCK appeared at 2 and cleared at 4. The expiration date stayed the same. |
| Updated eggs to 0 while milk and rice each had 2 units | Eggs showed OUT OF STOCK. Milk and rice each showed LOW STOCK. |
