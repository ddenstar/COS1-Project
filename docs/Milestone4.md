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

## Usability Improvements – Issue #15

I improved the inventory display by adding a menu title,
an inventory heading, and separators to make the output
easier to read.

I also fixed an issue where the program requested a new
quantity or expiration date before checking whether the
grocery existed. I created a reusable canUpdate()
function to handle this validation.

I updated the expiration date prompts to display the
valid number of days for each month and added a
goodbye message when exiting the application.

I tested the updated inventory display, missing grocery
validation, low-stock alerts, and empty inventory message.

## SQLite Database Integration – Issue #3

I integrated SQLite into my Inventory Tracker so grocery information is saved between runs. The application automatically loads saved groceries when it starts.

I resolved a compilation issue with the SQLite header and successfully built the application in Visual Studio.

## Final Database Testing

|Test|Result|
|---|---|
|Successfully connected to SQLite|Passed|
|Saved groceries between application restarts|Passed|
|Updated and saved grocery quantities|Passed|
|Updated and saved expiration dates|Passed|
|Displayed low-stock alerts after quantity updates|Passed|

All five database-related tests passed successfully.

## Future Development

I plan to add meal recommendations based on available groceries and the time of day.