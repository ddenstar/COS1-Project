# Milestone 4 – Grocery Inventory Tracker

Dennis Osagiede

## Class Organization – Issue #13

I improved the Inventory class by creating a reusable
findItemIndex() function to locate groceries within the
vector. I also made contains() a const function because
searching for an item should not modify the inventory.

## Testing and Validation – Issue #14

I tested my application with different inputs to make
sure it handles invalid entries without crashing or
changing existing inventory data.

| Test | Result |
|---|---|
| Entered abc, 9 and -1 as menu options | Passed |
| Entered an empty grocery name | Passed |
| Entered -5, 0, abc and 5x as starting quantities | Passed |
| Entered invalid months and February 29 and 30 in 2027 | Passed |
| Attempted to update a nonexistent grocery | Passed |
| Attempted to add MILK when milk already existed | Passed |
| Exited the application with code 0 | Passed |

All seven tests passed successfully.

## Usability Improvements Identified

During testing, I noticed that the application asks
for a new quantity before checking if the grocery
exists. I plan to correct this behavior in Issue #15
to improve the user experience.