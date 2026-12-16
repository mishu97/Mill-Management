# Mill-Management
1. Abstract
The Mess Meal Management System is a console-based application developed in C++. It is intended to organize common mess operations, including member records, daily meal entries, grocery purchases, expenses, payments, member balances, searching and reports. The system uses object-oriented programming concepts and text-file handling to keep records between program runs.
2. Introduction
Managing a shared mess manually can involve repeated calculations and scattered records. This project brings the main activities into one menu-driven program. Users can maintain member information, record meals and purchases, calculate a meal rate, record payments and review account balances.
3. Objectives
•	Maintain member information in a structured way.
•	Record breakfast, lunch and dinner against a member and date.
•	Record grocery purchases and other expenses separately.
•	Calculate the overall meal rate from recorded costs and meals.
•	Record member payments and calculate due or advance balances.
•	Search stored information and produce reports.
•	Use file handling so records can be loaded after restarting the program.
4. Scope and Assumptions
The application is designed as a single-user, menu-driven console program. Data is stored in local text files. Dates are entered in YYYY-MM-DD format. Meal values are represented as 0 or 1 for each meal period. The current design uses fixed-size object arrays in the management classes.
5. System Modules
5.1 Member Management
Add, view, search, update and delete member records. Member records are stored in members.txt in the format id|name|phone|room.
5.2 Meal Management
Record breakfast, lunch and dinner for a member on a date; view and update records; remove records; show member and monthly meal information. Data is stored in meals.txt.
5.3 Grocery and Shopping Management
Maintain grocery item, quantity, unit, price and purchase date. The total shopping cost is calculated from grocery records. Data is stored in grocery.txt.
5.4 Expense Management
Maintain other expenses such as utilities or maintenance, including amount, category and date. Data is stored in expenses.txt.
5.5 Meal Rate Calculation
Calculate the meal rate using (total grocery cost + other expenses) / total meals. The calculation cannot be performed when total meals is zero.
5.6 Payment Management
Record payment ID, member ID, amount, date and payment method. It supports viewing, searching, updating, deleting, individual member payment history and collection totals. Data is stored in payments.txt.
5.7 Member Account and Balance
For a selected member, calculate total meals, meal cost, total payments, due amount and advance balance using the current meal rate.
5.8 Search Information
Provide a central menu for searching member, meal, grocery, expense and payment information.
5.9 Monthly Reports
Provide member, meal, grocery, expense, payment and summary report options. The detailed monthly reports depend on the corresponding monthlyReport functions in the management classes.
6. Main Calculations
6.1 Total Meals
Total meals = sum of the member's breakfast, lunch and dinner values across the relevant meal records.
6.2 Meal Rate
Meal Rate = (Total Grocery Cost + Total Other Expense) / Total Meals. If Total Meals is zero, the system should report that the rate cannot be calculated.
6.3 Member Meal Cost
Member Meal Cost = Member Total Meals × Current Meal Rate.
6.4 Due and Advance
If Member Meal Cost is greater than Total Payment, Due = Member Meal Cost − Total Payment. Otherwise, Advance = Total Payment − Member Meal Cost.
7. File Handling and Data Format
File	Stored fields
members.txt	id | name | phone | room
meals.txt	memberId | date | breakfast | lunch | dinner
grocery.txt	id | itemName | quantity | unit | price | date
expenses.txt	id | name | amount | category | date
payments.txt	paymentId | memberId | amount | date | method
The application reads records from the corresponding files when management objects are initialized and writes updated records when data is added, changed or deleted.
8. Object-Oriented Design
•	Classes and objects: separate classes represent entities and management services.
•	Encapsulation: data fields are kept private or protected and accessed through public member functions.
•	Constructor: constructors initialize objects and connect management classes.
•	Inheritance and abstraction: Person is an abstract base class and Member derives from Person, according to the project design.
•	Polymorphism: the abstract display interface is overridden by the derived Member class.
•	Object arrays: management classes store collections of records in fixed-size arrays.
•	File handling: entity records provide save and load operations.
Other OOP topics such as function overloading, operator overloading and friend functions should only be listed in the final submission if those features are present in the final source code.
