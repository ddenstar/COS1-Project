# 🚀

# Project & Portfolio 1

### Student First & Last Name

Hello my name is [Dennis Osagiede]. I am a student from [Texas]. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.

<br>

## 📢 &nbsp; Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

⚙️ Overview - What I worked on this past week
I built a c++ console app where i can add groceries by name and quantity, view my inventor, and exit. I organized the code into three classes. groceryItem holds one item's name quantity, inventory sstores the list, and InventoryApp runs the menu

<br>
🌵 Challenges - What problems did I have & how I'm addressing them
<br> my first version printed  28297 after the grocery name. i fixed the output line and ran the same test again to confirm the extra number was gone. I aslo ran into a linker error because I had declared addItem() in inventory.h but still needed to define it  in inventory.ccp.

🏆 Accomplishments - What is something I "leveled up" on this week

i tested the tracker with 3 units of brown rice and 6 eggs. Both appeared in the list with the correct quantities. I learned why std::getline works well for names like "brown rice" and how a vector lets me add another grocery while keeping the first one. I also tested entering "eggs" as a quantity and confirmed the menu asked for a positive whole numver.
<br>
🔮 Next Steps - What I plan to prioritize and do next

i want to save groceries in a sql database so I can close the app, reopen it, and still see my inventory. my first test will be to save one item, restart the app, and check its name and quantity
<br>

### Week 1

 Overview - What I worked on this past week
I built a c++ console app where i can add groceries by name and quantity, view my inventor, and exit. I organized the code into three classes. groceryItem holds one item's name quantity, inventory sstores the list, and InventoryApp runs the menu

<br>
🌵 Challenges - What problems did I have & how I'm addressing them
<br> my first version printed  28297 after the grocery name. i fixed the output line and ran the same test again to confirm the extra number was gone. I aslo ran into a linker error because I had declared addItem() in inventory.h but still needed to define it  in inventory.ccp.

🏆 Accomplishments - What is something I "leveled up" on this week

i tested the tracker with 3 units of brown rice and 6 eggs. Both appeared in the list with the correct quantities. I learned why std::getline works well for names like "brown rice" and how a vector lets me add another grocery while keeping the first one. I also tested entering "eggs" as a quantity and confirmed the menu asked for a positive whole numver.
<br>
🔮 Next Steps - What I plan to prioritize and do next

i want to save groceries in a sql database so I can close the app, reopen it, and still see my inventory. my first test will be to save one item, restart the app, and check its name and quantity

### Week 2
Overview
This week I added an Update quantity option to my C++ grocery tracker. If I have six eggs and expend two, I can then change the number to four and see the update when I check my inventory.

Challenges
When I run out of a grocery I wanted the tracker to accept zero and reject negative quantities. I tried this by changing 6 eggs to 4 and putting in -1. The count was still 4. I entered 0 and eggs were still on the list with 0 remaining.

Accomplishments
I learned to give each class a clear job. Inventory searches for the grocery by name. GroceryItem decides whether it wants to take the new quantity or not. The quantity is private, so all updates must go through setQuantity().

Next Steps
I will review the Day 3 try/catch example and work on Issue #7 before Week 3. I’ll try potato as a menu choice and 6x as a quantity, then enter a valid choice to see that I can continue to use the tracker.


### Week 3

Stay tuned, this stand up is coming soon...

### Week 4

My final stand up...
