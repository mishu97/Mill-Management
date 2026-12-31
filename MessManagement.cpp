#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>
#include <limits>
using namespace std;

// ================= PERSON CLASS =================

class Person
{
protected:
    string name;

public:
    Person()
    {
        name = "";
    }

    Person(string n)
    {
        name = n;
    }

    virtual void display() const = 0;

    virtual ~Person() {}
};

// ================= MEMBER CLASS =================

class Member : public Person
{
private:
    int id;
    string phone;
    string room;

public:
    Member() : Person()
    {
        id = 0;
        phone = "";
        room = "";
    }

    Member(int i, string n, string p, string r) : Person(n)
    {
        id = i;
        phone = p;
        room = r;
    }

    int getId() const
    {
        return id;
    }

    string getName() const
    {
        return name;
    }

    void display() const override
    {
        cout << left << setw(10) << id
             << setw(20) << name
             << setw(18) << phone
             << setw(10) << room << endl;
    }

    void save(ofstream &file)
    {
        file << id << "|" << name << "|"
             << phone << "|" << room << endl;
    }

    void load(int i, string n, string p, string r)
    {
        id = i;
        name = n;
        phone = p;
        room = r;
    }

    void update(string n, string p, string r)
    {
        name = n;
        phone = p;
        room = r;
    }
};

// ================= MEMBER MANAGEMENT =================

class MemberManagement
{
private:
    Member members[100];
    int count;

public:
    MemberManagement()
    {
        count = 0;
        loadFromFile();
    }

    // Save Member Data
    void saveToFile()
    {
        ofstream file("members.txt");

        for (int i = 0; i < count; i++)
        {
            members[i].save(file);
        }

        file.close();
    }

    // Load Member Data
    void loadFromFile()
    {
        ifstream file("members.txt");

        if (!file)
            return;

        string line;

        while (getline(file, line) && count < 100)
        {
            stringstream ss(line);

            string id, name, phone, room;

            getline(ss, id, '|');
            getline(ss, name, '|');
            getline(ss, phone, '|');
            getline(ss, room, '|');

            try
            {
                members[count] = Member(
                    stoi(id), name, phone, room
                );

                count++;
            }
            catch (...)
            {
                continue;
            }
        }

        file.close();
    }

    // Search By ID
    int searchMember(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (members[i].getId() == id)
                return i;
        }

        return -1;
    }

    // Search By Name (Function Overloading)
    int searchMember(string name)
    {
        for (int i = 0; i < count; i++)
        {
            if (members[i].getName() == name)
                return i;
        }

        return -1;
    }

    // Get Member Name By ID
    string getMemberName(int id)
    {
        int index = searchMember(id);

        if (index != -1)
            return members[index].getName();

        return "Unknown";
    }

    // Add Member
    void addMember()
    {
        if (count >= 100)
        {
            cout << "Member List Full!\n";
            return;
        }

        int id;
        string name, phone, room;

        cout << "Enter Member ID: ";
        cin >> id;

        if (searchMember(id) != -1)
        {
            cout << "Member ID Already Exists!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Phone: ";
        getline(cin, phone);

        cout << "Enter Room: ";
        getline(cin, room);

        members[count] = Member(id, name, phone, room);
        count++;

        saveToFile();

        cout << "Member Added Successfully!\n";
    }

    // View Members
    void viewMembers()
    {
        cout << "\n========== MEMBER LIST ==========\n";

        cout << left << setw(10) << "ID"
             << setw(20) << "Name"
             << setw(18) << "Phone"
             << setw(10) << "Room" << endl;

        for (int i = 0; i < count; i++)
        {
            members[i].display();
        }

        if (count == 0)
            cout << "No Member Found!\n";
    }

    // Search Member
    void search()
    {
        int choice;

        cout << "1. Search By ID\n";
        cout << "2. Search By Name\n";
        cout << "Enter Choice: ";
        cin >> choice;

        int index = -1;

        if (choice == 1)
        {
            int id;

            cout << "Enter ID: ";
            cin >> id;

            index = searchMember(id);
        }
        else if (choice == 2)
        {
            string name;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter Name: ";
            getline(cin, name);

            index = searchMember(name);
        }
        else
        {
            cout << "Invalid Choice!\n";
            return;
        }

        if (index != -1)
        {
            cout << "\nMember Found:\n";
            members[index].display();
        }
        else
        {
            cout << "Member Not Found!\n";
        }
    }

    // Update Member
    void updateMember()
    {
        int id;

        cout << "Enter Member ID: ";
        cin >> id;

        int index = searchMember(id);

        if (index == -1)
        {
            cout << "Member Not Found!\n";
            return;
        }

        string name, phone, room;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Name: ";
        getline(cin, name);

        cout << "Enter New Phone: ";
        getline(cin, phone);

        cout << "Enter New Room: ";
        getline(cin, room);

        members[index].update(name, phone, room);

        saveToFile();

        cout << "Member Updated Successfully!\n";
    }

    // Delete Member
    void deleteMember()
    {
        int id;

        cout << "Enter Member ID: ";
        cin >> id;

        int index = searchMember(id);

        if (index == -1)
        {
            cout << "Member Not Found!\n";
            return;
        }

        for (int i = index; i < count - 1; i++)
        {
            members[i] = members[i + 1];
        }

        count--;

        saveToFile();

        cout << "Member Deleted Successfully!\n";
    }

    // Member Menu
    void menu()
    {
        int choice;

        do
        {
            cout << "\n====== MEMBER MANAGEMENT ======\n";
            cout << "1. Add Member\n";
            cout << "2. View Members\n";
            cout << "3. Search Member\n";
            cout << "4. Update Member\n";
            cout << "5. Delete Member\n";
            cout << "6. Back To Main Menu\n";

            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1:
                    addMember();
                    break;

                case 2:
                    viewMembers();
                    break;

                case 3:
                    search();
                    break;

                case 4:
                    updateMember();
                    break;

                case 5:
                    deleteMember();
                    break;

                case 6:
                    cout << "Returning To Main Menu...\n";
                    break;

                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 6);
    }
};

// ================= MEAL CLASS =================

class Meal
{
private:
    int memberId;
    string date;
    int breakfast;
    int lunch;
    int dinner;

public:
    Meal()
    {
        memberId = 0;
        date = "";
        breakfast = 0;
        lunch = 0;
        dinner = 0;
    }

    Meal(int id, string d, int b, int l, int dn)
    {
        memberId = id;
        date = d;
        breakfast = b;
        lunch = l;
        dinner = dn;
    }

    int getMemberId() const
    {
        return memberId;
    }

    string getDate() const
    {
        return date;
    }

    int getTotal() const
    {
        return breakfast + lunch + dinner;
    }

    void display(string name) const
    {
        cout << left << setw(10) << memberId
             << setw(18) << name
             << setw(12) << date
             << setw(10) << breakfast
             << setw(10) << lunch
             << setw(10) << dinner
             << setw(10) << getTotal() << endl;
    }

    void save(ofstream &file)
    {
        file << memberId << "|" << date << "|"
             << breakfast << "|" << lunch << "|"
             << dinner << endl;
    }

    void load(int id, string d, int b, int l, int dn)
    {
        memberId = id;
        date = d;
        breakfast = b;
        lunch = l;
        dinner = dn;
    }

    void update(int b, int l, int dn)
    {
        breakfast = b;
        lunch = l;
        dinner = dn;
    }
};

// ================= MEAL MANAGEMENT =================

class MealManagement
{
private:
    Meal meals[1000];
    int count;

    MemberManagement &memberSystem;

public:
    MealManagement(MemberManagement &m) : memberSystem(m)
    {
        count = 0;
        loadFromFile();
    }

    // Save Meal Data
    void saveToFile()
    {
        ofstream file("meals.txt");

        for (int i = 0; i < count; i++)
        {
            meals[i].save(file);
        }

        file.close();
    }

    // Load Meal Data
    void loadFromFile()
    {
        ifstream file("meals.txt");

        if (!file)
            return;

        string line;

        while (getline(file, line) && count < 1000)
        {
            stringstream ss(line);

            string id, date, b, l, dn;

            getline(ss, id, '|');
            getline(ss, date, '|');
            getline(ss, b, '|');
            getline(ss, l, '|');
            getline(ss, dn, '|');

            try
            {
                meals[count].load(
                    stoi(id), date, stoi(b), stoi(l), stoi(dn)
                );

                count++;
            }
            catch (...)
            {
                continue;
            }
        }

        file.close();
    }

    // Find Meal
    int findMeal(int id, string date)
    {
        for (int i = 0; i < count; i++)
        {
            if (meals[i].getMemberId() == id &&
                meals[i].getDate() == date)
            {
                return i;
            }
        }

        return -1;
    }

    // Add Meal
    void addMeal()
    {
        if (count >= 1000)
        {
            cout << "Meal Record Full!\n";
            return;
        }

        int id, b, l, dn;
        string date;

        cout << "Enter Member ID: ";
        cin >> id;

        if (memberSystem.searchMember(id) == -1)
        {
            cout << "Member Not Found!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Date (YYYY-MM-DD): ";
        getline(cin, date);

        if (date.length() != 10 ||
            date[4] != '-' || date[7] != '-')
        {
            cout << "Invalid Date Format!\n";
            return;
        }

        if (findMeal(id, date) != -1)
        {
            cout << "Duplicate Meal Not Allowed!\n";
            return;
        }

        cout << "Breakfast (0 or 1): ";
        cin >> b;

        cout << "Lunch (0 or 1): ";
        cin >> l;

        cout << "Dinner (0 or 1): ";
        cin >> dn;

        if ((b != 0 && b != 1) ||
            (l != 0 && l != 1) ||
            (dn != 0 && dn != 1))
        {
            cout << "Meal Value Must Be 0 or 1!\n";
            return;
        }

        meals[count] = Meal(id, date, b, l, dn);

        count++;

        saveToFile();

        cout << "Meal Added Successfully!\n";
    }

    // View Daily Meal
    void viewDailyMeal()
    {
        string date;
        bool found = false;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Date (YYYY-MM-DD): ";
        getline(cin, date);

        cout << "\n========== DAILY MEAL ==========\n";

        cout << left << setw(10) << "ID"
             << setw(18) << "Name"
             << setw(12) << "Date"
             << setw(10) << "Breakfast"
             << setw(10) << "Lunch"
             << setw(10) << "Dinner"
             << setw(10) << "Total" << endl;

        for (int i = 0; i < count; i++)
        {
            if (meals[i].getDate() == date)
            {
                meals[i].display(
                    memberSystem.getMemberName(
                        meals[i].getMemberId()
                    )
                );

                found = true;
            }
        }

        if (!found)
            cout << "No Meal Record Found!\n";
    }

    // Update Meal
    void updateMeal()
    {
        int id;
        string date;

        cout << "Enter Member ID: ";
        cin >> id;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Date (YYYY-MM-DD): ";
        getline(cin, date);

        int index = findMeal(id, date);

        if (index == -1)
        {
            cout << "Meal Record Not Found!\n";
            return;
        }

        int b, l, dn;

        cout << "New Breakfast (0 or 1): ";
        cin >> b;

        cout << "New Lunch (0 or 1): ";
        cin >> l;

        cout << "New Dinner (0 or 1): ";
        cin >> dn;

        if ((b != 0 && b != 1) ||
            (l != 0 && l != 1) ||
            (dn != 0 && dn != 1))
        {
            cout << "Invalid Meal Value!\n";
            return;
        }

        meals[index].update(b, l, dn);

        saveToFile();

        cout << "Meal Updated Successfully!\n";
    }

    // Delete Meal
    void deleteMeal()
    {
        int id;
        string date;

        cout << "Enter Member ID: ";
        cin >> id;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Date (YYYY-MM-DD): ";
        getline(cin, date);

        int index = findMeal(id, date);

        if (index == -1)
        {
            cout << "Meal Record Not Found!\n";
            return;
        }

        for (int i = index; i < count - 1; i++)
        {
            meals[i] = meals[i + 1];
        }

        count--;

        saveToFile();

        cout << "Meal Deleted Successfully!\n";
    }

    // Individual Member Meal
    void individualMeal()
    {
        int id;
        int total = 0;
        bool found = false;

        cout << "Enter Member ID: ";
        cin >> id;

        cout << "\n====== INDIVIDUAL MEAL ======\n";

        for (int i = 0; i < count; i++)
        {
            if (meals[i].getMemberId() == id)
            {
                meals[i].display(
                    memberSystem.getMemberName(
                        meals[i].getMemberId()
                    )
                );

                total += meals[i].getTotal();

                found = true;
            }
        }

        if (found)
            cout << "\nTotal Meal: " << total << endl;
        else
            cout << "No Meal Record Found!\n";
    }

    // Monthly Meal Report
    void monthlyReport()
    {
        string month;
        int total = 0;
        bool found = false;

        cout << "Enter Month (YYYY-MM): ";
        cin >> month;

        cout << "\n====== MONTHLY MEAL REPORT ======\n";

        for (int i = 0; i < count; i++)
        {
            if (meals[i].getDate().substr(0, 7) == month)
            {
                meals[i].display(
                    memberSystem.getMemberName(
                        meals[i].getMemberId()
                    )
                );

                total += meals[i].getTotal();

                found = true;
            }
        }

        if (found)
            cout << "\nTotal Monthly Meals: " << total << endl;
        else
            cout << "No Meal Record Found!\n";
    }
//add
    int getTotalMeals()
{
    int total = 0;

    for (int i = 0; i < count; i++)
    {
        total += meals[i].getTotal();
    }

    return total;
}
//add

// Get Individual Member Total Meals
int getMemberTotalMeals(int memberId)
{
    int total = 0;

    for (int i = 0; i < count; i++)
    {
        if (meals[i].getMemberId() == memberId)
        {
            total += meals[i].getTotal();
        }
    }

    return total;
}
//add
// Search Meal By Member ID
void searchMealByMember()
{
    int memberId;
    bool found = false;

    cout << "\nEnter Member ID: ";
    cin >> memberId;

    string memberName =
        memberSystem.getMemberName(memberId);

    if (memberName == "Unknown")
    {
        cout << "Member Not Found!\n";
        return;
    }

    cout << "\nMeal Records of " << memberName << endl;

    for (int i = 0; i < count; i++)
    {
        if (meals[i].getMemberId() == memberId)
        {
            meals[i].display(memberName);
            found = true;
        }
    }

    if (!found)
        cout << "No Meal Records Found!\n";
}

    // Meal Menu
    void menu()
    {
        int choice;

        do
        {
            cout << "\n====== MEAL MANAGEMENT ======\n";
            cout << "1. Add Daily Meal\n";
            cout << "2. View Daily Meal\n";
            cout << "3. Update Meal\n";
            cout << "4. Delete Meal\n";
            cout << "5. Individual Member Meal\n";
            cout << "6. Monthly Meal Report\n";
            cout << "7. Back To Main Menu\n";

            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1:
                    addMeal();
                    break;

                case 2:
                    viewDailyMeal();
                    break;

                case 3:
                    updateMeal();
                    break;

                case 4:
                    deleteMeal();
                    break;

                case 5:
                    individualMeal();
                    break;

                case 6:
                    monthlyReport();
                    break;

                case 7:
                    cout << "Returning To Main Menu...\n";
                    break;

                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 7);
    }
};


// ================= GROCERY CLASS =================

class Grocery
{
private:
    int id;
    string itemName;
    double quantity;
    string unit;
    double price;
    string date;

public:
    Grocery()
    {
        id = 0;
        itemName = "";
        quantity = 0;
        unit = "";
        price = 0;
        date = "";
    }

    Grocery(int i, string n, double q, string u,
            double p, string d)
    {
        id = i;
        itemName = n;
        quantity = q;
        unit = u;
        price = p;
        date = d;
    }

    int getId() const
    {
        return id;
    }

    string getName() const
    {
        return itemName;
    }

    string getDate() const
    {
        return date;
    }

    double getTotalCost() const
    {
        return quantity * price;
    }

    void display() const
    {
        cout << left << setw(8) << id
             << setw(18) << itemName
             << setw(12) << quantity
             << setw(10) << unit
             << setw(12) << price
             << setw(12) << getTotalCost()
             << setw(12) << date << endl;
    }

    void save(ofstream &file)
    {
        file << id << "|" << itemName << "|"
             << quantity << "|" << unit << "|"
             << price << "|" << date << endl;
    }

    void load(int i, string n, double q, string u,
              double p, string d)
    {
        id = i;
        itemName = n;
        quantity = q;
        unit = u;
        price = p;
        date = d;
    }

    void update(string n, double q, string u,
                double p, string d)
    {
        itemName = n;
        quantity = q;
        unit = u;
        price = p;
        date = d;
    }
};


// ================= GROCERY MANAGEMENT =================

class GroceryManagement
{
private:
    Grocery groceries[500];
    int count;

public:

    // Search Grocery By ID
void searchGroceryById()
{
    int id;

    cout << "\nEnter Grocery ID: ";
    cin >> id;

    int index = searchGrocery(id);

    if (index == -1)
    {
        cout << "Grocery Not Found!\n";
        return;
    }

    groceries[index].display();
}

    GroceryManagement()
    {
        count = 0;
        loadFromFile();
    }

    // Save Grocery Data
    void saveToFile()
    {
        ofstream file("grocery.txt");

        for (int i = 0; i < count; i++)
        {
            groceries[i].save(file);
        }

        file.close();
    }

    // Load Grocery Data
    void loadFromFile()
    {
        ifstream file("grocery.txt");

        if (!file)
            return;

        string line;

        while (getline(file, line) && count < 500)
        {
            stringstream ss(line);

            string id, name, quantity, unit, price, date;

            getline(ss, id, '|');
            getline(ss, name, '|');
            getline(ss, quantity, '|');
            getline(ss, unit, '|');
            getline(ss, price, '|');
            getline(ss, date, '|');

            try
            {
                groceries[count].load(
                    stoi(id),
                    name,
                    stod(quantity),
                    unit,
                    stod(price),
                    date
                );

                count++;
            }
            catch (...)
            {
                continue;
            }
        }

        file.close();
    }

    // Find Grocery By ID
    int searchGrocery(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (groceries[i].getId() == id)
                return i;
        }

        return -1;
    }

    // Add Grocery
    void addGrocery()
    {
        if (count >= 500)
        {
            cout << "Grocery List Full!\n";
            return;
        }

        int id;
        string name, unit, date;
        double quantity, price;

        cout << "Enter Grocery ID: ";
        cin >> id;

        if (searchGrocery(id) != -1)
        {
            cout << "Grocery ID Already Exists!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Item Name: ";
        getline(cin, name);

        cout << "Enter Quantity: ";
        cin >> quantity;

        if (quantity <= 0)
        {
            cout << "Invalid Quantity!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Unit (kg/litre/piece): ";
        getline(cin, unit);

        cout << "Enter Price Per Unit: ";
        cin >> price;

        if (price < 0)
        {
            cout << "Invalid Price!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Date (YYYY-MM-DD): ";
        getline(cin, date);

        if (date.length() != 10 ||
            date[4] != '-' || date[7] != '-')
        {
            cout << "Invalid Date Format!\n";
            return;
        }

        groceries[count] = Grocery(
            id, name, quantity, unit, price, date
        );

        count++;

        saveToFile();

        cout << "Grocery Added Successfully!\n";
    }

    // View Grocery
    void viewGrocery()
    {
        cout << "\n========== GROCERY LIST ==========\n";

        cout << left << setw(8) << "ID"
             << setw(18) << "Item Name"
             << setw(12) << "Quantity"
             << setw(10) << "Unit"
             << setw(12) << "Unit Price"
             << setw(12) << "Total"
             << setw(12) << "Date" << endl;

        for (int i = 0; i < count; i++)
        {
            groceries[i].display();
        }

        if (count == 0)
            cout << "No Grocery Record Found!\n";
    }

    // Search Grocery
    void search()
    {
        int id;

        cout << "Enter Grocery ID: ";
        cin >> id;

        int index = searchGrocery(id);

        if (index != -1)
        {
            cout << "\nGrocery Found:\n";
            groceries[index].display();
        }
        else
        {
            cout << "Grocery Not Found!\n";
        }
    }

    // Update Grocery
    void updateGrocery()
    {
        int id;

        cout << "Enter Grocery ID: ";
        cin >> id;

        int index = searchGrocery(id);

        if (index == -1)
        {
            cout << "Grocery Not Found!\n";
            return;
        }

        string name, unit, date;
        double quantity, price;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Item Name: ";
        getline(cin, name);

        cout << "Enter New Quantity: ";
        cin >> quantity;

        if (quantity <= 0)
        {
            cout << "Invalid Quantity!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Unit: ";
        getline(cin, unit);

        cout << "Enter New Price Per Unit: ";
        cin >> price;

        if (price < 0)
        {
            cout << "Invalid Price!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Date (YYYY-MM-DD): ";
        getline(cin, date);

        if (date.length() != 10 ||
            date[4] != '-' || date[7] != '-')
        {
            cout << "Invalid Date Format!\n";
            return;
        }

        groceries[index].update(
            name, quantity, unit, price, date
        );

        saveToFile();

        cout << "Grocery Updated Successfully!\n";
    }

    // Delete Grocery
    void deleteGrocery()
    {
        int id;

        cout << "Enter Grocery ID: ";
        cin >> id;

        int index = searchGrocery(id);

        if (index == -1)
        {
            cout << "Grocery Not Found!\n";
            return;
        }

        for (int i = index; i < count - 1; i++)
        {
            groceries[i] = groceries[i + 1];
        }

        count--;

        saveToFile();

        cout << "Grocery Deleted Successfully!\n";
    }

    // Total Shopping Cost
    void totalShoppingCost()
    {
        double total = 0;

        for (int i = 0; i < count; i++)
        {
            total += groceries[i].getTotalCost();
        }

        cout << "\nTotal Shopping Cost: "
             << fixed << setprecision(2)
             << total << endl;
    }

    // Monthly Grocery Report
    void monthlyReport()
    {
        string month;
        double total = 0;
        bool found = false;

        cout << "Enter Month (YYYY-MM): ";
        cin >> month;

        if (month.length() != 7 || month[4] != '-')
        {
            cout << "Invalid Month Format!\n";
            return;
        }

        cout << "\n====== MONTHLY GROCERY REPORT ======\n";

        for (int i = 0; i < count; i++)
        {
            if (groceries[i].getDate().substr(0, 7) == month)
            {
                groceries[i].display();

                total += groceries[i].getTotalCost();
                found = true;
            }
        }

        if (found)
        {
            cout << "\nMonthly Shopping Cost: "
                 << fixed << setprecision(2)
                 << total << endl;
        }
        else
        {
            cout << "No Grocery Record Found!\n";
        }
    }

    //add korlam
    double getTotalShoppingCost()
{
    double total = 0;

    for (int i = 0; i < count; i++)
    {
        total += groceries[i].getTotalCost();
    }

    return total;
}
    // Grocery Menu
    void menu()
    {
        int choice;

        do
        {
            cout << "\n====== GROCERY MANAGEMENT ======\n";
            cout << "1. Add Grocery\n";
            cout << "2. View Grocery\n";
            cout << "3. Search Grocery\n";
            cout << "4. Update Grocery\n";
            cout << "5. Delete Grocery\n";
            cout << "6. Total Shopping Cost\n";
            cout << "7. Monthly Grocery Report\n";
            cout << "8. Back To Main Menu\n";

            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1:
                    addGrocery();
                    break;

                case 2:
                    viewGrocery();
                    break;

                case 3:
                    search();
                    break;

                case 4:
                    updateGrocery();
                    break;

                case 5:
                    deleteGrocery();
                    break;

                case 6:
                    totalShoppingCost();
                    break;

                case 7:
                    monthlyReport();
                    break;

                case 8:
                    cout << "Returning To Main Menu...\n";
                    break;

                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 8);
    }
};


// ================= EXPENSE CLASS =================

class Expense
{
private:
    int id;
    string name;
    double amount;
    string category;
    string date;

public:
    Expense()
    {
        id = 0;
        name = "";
        amount = 0;
        category = "";
        date = "";
    }

    Expense(int i, string n, double a,
            string c, string d)
    {
        id = i;
        name = n;
        amount = a;
        category = c;
        date = d;
    }

    int getId() const
    {
        return id;
    }

    string getDate() const
    {
        return date;
    }

    double getAmount() const
    {
        return amount;
    }

    void display() const
    {
        cout << left << setw(8) << id
             << setw(20) << name
             << setw(15) << category
             << setw(12) << amount
             << setw(12) << date << endl;
    }

    void save(ofstream &file)
    {
        file << id << "|" << name << "|"
             << amount << "|" << category
             << "|" << date << endl;
    }

    void load(int i, string n, double a,
              string c, string d)
    {
        id = i;
        name = n;
        amount = a;
        category = c;
        date = d;
    }

    void update(string n, double a,
                string c, string d)
    {
        name = n;
        amount = a;
        category = c;
        date = d;
    }
};


// ================= EXPENSE MANAGEMENT =================

class ExpenseManagement
{
private:
    Expense expenses[500];
    int count;

public:

    // Search Expense By ID
void searchExpenseById()
{
    int id;

    cout << "\nEnter Expense ID: ";
    cin >> id;

    int index = searchExpense(id);

    if (index == -1)
    {
        cout << "Expense Not Found!\n";
        return;
    }

    expenses[index].display();
}

    ExpenseManagement()
    {
        count = 0;
        loadFromFile();
    }

    // Save Data
    void saveToFile()
    {
        ofstream file("expenses.txt");

        for (int i = 0; i < count; i++)
        {
            expenses[i].save(file);
        }

        file.close();
    }

    // Load Data
    void loadFromFile()
    {
        ifstream file("expenses.txt");

        if (!file)
            return;

        string line;

        while (getline(file, line) && count < 500)
        {
            stringstream ss(line);

            string id, name, amount, category, date;

            getline(ss, id, '|');
            getline(ss, name, '|');
            getline(ss, amount, '|');
            getline(ss, category, '|');
            getline(ss, date, '|');

            try
            {
                expenses[count].load(
                    stoi(id), name, stod(amount),
                    category, date
                );

                count++;
            }
            catch (...)
            {
                continue;
            }
        }

        file.close();
    }

    // Search By ID
    int searchExpense(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (expenses[i].getId() == id)
                return i;
        }

        return -1;
    }

    // Add Expense
    void addExpense()
    {
        if (count >= 500)
        {
            cout << "Expense List Full!\n";
            return;
        }

        int id;
        string name, category, date;
        double amount;

        cout << "Enter Expense ID: ";
        cin >> id;

        if (searchExpense(id) != -1)
        {
            cout << "Expense ID Already Exists!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Expense Name: ";
        getline(cin, name);

        cout << "Enter Amount: ";
        cin >> amount;

        if (amount < 0)
        {
            cout << "Invalid Amount!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter Category: ";
        getline(cin, category);

        cout << "Enter Date (YYYY-MM-DD): ";
        getline(cin, date);

        if (date.length() != 10 ||
            date[4] != '-' || date[7] != '-')
        {
            cout << "Invalid Date Format!\n";
            return;
        }

        expenses[count] = Expense(
            id, name, amount, category, date
        );

        count++;

        saveToFile();

        cout << "Expense Added Successfully!\n";
    }

    // View Expenses
    void viewExpenses()
    {
        cout << "\n========== EXPENSE LIST ==========\n";

        cout << left << setw(8) << "ID"
             << setw(20) << "Name"
             << setw(15) << "Category"
             << setw(12) << "Amount"
             << setw(12) << "Date" << endl;

        for (int i = 0; i < count; i++)
        {
            expenses[i].display();
        }

        if (count == 0)
            cout << "No Expense Found!\n";
    }

    // Search Expense
    void search()
    {
        int id;

        cout << "Enter Expense ID: ";
        cin >> id;

        int index = searchExpense(id);

        if (index != -1)
        {
            cout << "\nExpense Found:\n";
            expenses[index].display();
        }
        else
        {
            cout << "Expense Not Found!\n";
        }
    }

    // Update Expense
    void updateExpense()
    {
        int id;

        cout << "Enter Expense ID: ";
        cin >> id;

        int index = searchExpense(id);

        if (index == -1)
        {
            cout << "Expense Not Found!\n";
            return;
        }

        string name, category, date;
        double amount;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Expense Name: ";
        getline(cin, name);

        cout << "Enter New Amount: ";
        cin >> amount;

        if (amount < 0)
        {
            cout << "Invalid Amount!\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter New Category: ";
        getline(cin, category);

        cout << "Enter New Date (YYYY-MM-DD): ";
        getline(cin, date);

        if (date.length() != 10 ||
            date[4] != '-' || date[7] != '-')
        {
            cout << "Invalid Date Format!\n";
            return;
        }

        expenses[index].update(
            name, amount, category, date
        );

        saveToFile();

        cout << "Expense Updated Successfully!\n";
    }

    // Delete Expense
    void deleteExpense()
    {
        int id;

        cout << "Enter Expense ID: ";
        cin >> id;

        int index = searchExpense(id);

        if (index == -1)
        {
            cout << "Expense Not Found!\n";
            return;
        }

        for (int i = index; i < count - 1; i++)
        {
            expenses[i] = expenses[i + 1];
        }

        count--;

        saveToFile();

        cout << "Expense Deleted Successfully!\n";
    }

    // Total Expense
    void totalExpense()
    {
        double total = 0;

        for (int i = 0; i < count; i++)
        {
            total += expenses[i].getAmount();
        }

        cout << "\nTotal Expense: "
             << fixed << setprecision(2)
             << total << " Taka\n";
    }

    // Monthly Report
    void monthlyReport()
    {
        string month;
        double total = 0;
        bool found = false;

        cout << "Enter Month (YYYY-MM): ";
        cin >> month;

        if (month.length() != 7 || month[4] != '-')
        {
            cout << "Invalid Month Format!\n";
            return;
        }

        cout << "\n====== MONTHLY EXPENSE REPORT ======\n";

        for (int i = 0; i < count; i++)
        {
            if (expenses[i].getDate().substr(0, 7) == month)
            {
                expenses[i].display();

                total += expenses[i].getAmount();
                found = true;
            }
        }

        if (found)
        {
            cout << "\nMonthly Total Expense: "
                 << total << " Taka\n";
        }
        else
        {
            cout << "No Expense Found!\n";
        }
    }

    double getTotalExpense()
{
    double total = 0;

    for (int i = 0; i < count; i++)
    {
        total += expenses[i].getAmount();
    }

    return total;
}
    // Expense Menu
    void menu()
    {
        int choice;

        do
        {
            cout << "\n====== EXPENSE MANAGEMENT ======\n";
            cout << "1. Add Expense\n";
            cout << "2. View Expenses\n";
            cout << "3. Search Expense\n";
            cout << "4. Update Expense\n";
            cout << "5. Delete Expense\n";
            cout << "6. Total Expense\n";
            cout << "7. Monthly Expense Report\n";
            cout << "8. Back To Main Menu\n";

            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1: addExpense(); break;
                case 2: viewExpenses(); break;
                case 3: search(); break;
                case 4: updateExpense(); break;
                case 5: deleteExpense(); break;
                case 6: totalExpense(); break;
                case 7: monthlyReport(); break;
                case 8:
                    cout << "Returning To Main Menu...\n";
                    break;
                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 8);
    }
};


// ================= MEAL RATE CALCULATION =================

class MealRateCalculation
{
private:
    GroceryManagement &grocerySystem;
    ExpenseManagement &expenseSystem;
    MealManagement &mealSystem;

public:

    MealRateCalculation(
        GroceryManagement &g,
        ExpenseManagement &e,
        MealManagement &m
    ) : grocerySystem(g),
        expenseSystem(e),
        mealSystem(m)
    {
    }

    void calculateMealRate()
    {
        double groceryCost =
            grocerySystem.getTotalShoppingCost();

        double otherExpense =
            expenseSystem.getTotalExpense();

        int totalMeals =
            mealSystem.getTotalMeals();

        double totalCost = groceryCost + otherExpense;

        cout << "\n====== MEAL RATE CALCULATION ======\n";

        cout << fixed << setprecision(2);

        cout << "Total Grocery Cost: "
             << groceryCost << " Taka\n";

        cout << "Total Other Expense: "
             << otherExpense << " Taka\n";

        cout << "Total Cost: "
             << totalCost << " Taka\n";

        cout << "Total Meals: "
             << totalMeals << endl;

        if (totalMeals == 0)
        {
            cout << "Cannot Calculate Meal Rate!\n";
            return;
        }

        double mealRate = totalCost / totalMeals;

        cout << "\nMeal Rate: "
             << mealRate << " Taka\n";
    }
    // Get Current Meal Rate
double getCurrentMealRate()
{
    double groceryCost =
        grocerySystem.getTotalShoppingCost();

    double otherExpense =
        expenseSystem.getTotalExpense();

    int totalMeals =
        mealSystem.getTotalMeals();

    if (totalMeals == 0)
    {
        return 0;
    }

    return (groceryCost + otherExpense) / totalMeals;
}
//main menu
    void menu()
    {
        int choice;

        do
        {
            cout << "\n====== MEAL RATE CALCULATION ======\n";

            cout << "1. Calculate Meal Rate\n";
            cout << "2. Back To Main Menu\n";

            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1:
                    calculateMealRate();
                    break;

                case 2:
                    cout << "Returning To Main Menu...\n";
                    break;

                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 2);
    }
};

// ================= PAYMENT CLASS =================

class Payment
{
private:
    int paymentId;
    int memberId;
    double amount;
    string date;
    string method;

public:
    Payment()
    {
        paymentId = 0;
        memberId = 0;
        amount = 0;
        date = "";
        method = "";
    }

    Payment(int pId, int mId, double a, string d, string mt)
    {
        paymentId = pId;
        memberId = mId;
        amount = a;
        date = d;
        method = mt;
    }

    int getPaymentId() const
    {
        return paymentId;
    }

    int getMemberId() const
    {
        return memberId;
    }

    double getAmount() const
    {
        return amount;
    }

    string getDate() const
    {
        return date;
    }

    void display(string memberName) const
    {
        cout << left
             << setw(12) << paymentId
             << setw(12) << memberId
             << setw(20) << memberName
             << setw(12) << amount
             << setw(15) << date
             << method << endl;
    }

    void save(ofstream &file) const
    {
        file << paymentId << "|"
             << memberId << "|"
             << amount << "|"
             << date << "|"
             << method << endl;
    }

    void load(string line)
    {
        stringstream ss(line);
        string value;

        getline(ss, value, '|');
        paymentId = stoi(value);

        getline(ss, value, '|');
        memberId = stoi(value);

        getline(ss, value, '|');
        amount = stod(value);

        getline(ss, date, '|');
        getline(ss, method);
    }

    void update(double a, string d, string mt)
    {
        amount = a;
        date = d;
        method = mt;
    }
};


// ================= PAYMENT MANAGEMENT =================

class PaymentManagement
{
private:
    Payment payments[1000];
    int count;
    MemberManagement &memberSystem;

    void saveToFile()
    {
        ofstream file("payments.txt");

        for (int i = 0; i < count; i++)
        {
            payments[i].save(file);
        }

        file.close();
    }

    void loadFromFile()
    {
        ifstream file("payments.txt");
        string line;

        count = 0;

        while (getline(file, line) && count < 1000)
        {
            if (line.empty())
                continue;

            try
            {
                payments[count].load(line);
                count++;
            }
            catch (...)
            {
                cout << "Invalid payment record skipped!\n";
            }
        }

        file.close();
    }

    int findPayment(int id)
    {
        for (int i = 0; i < count; i++)
        {
            if (payments[i].getPaymentId() == id)
                return i;
        }

        return -1;
    }

public:
    PaymentManagement(MemberManagement &m)
        : memberSystem(m)
    {
        count = 0;
        loadFromFile();
    }

    // 1. Add Payment
    void addPayment()
    {
        if (count >= 1000)
        {
            cout << "Payment Storage Full!\n";
            return;
        }

        int pId, mId;
        double amount;
        string date, method;

        cout << "\nEnter Payment ID: ";
        cin >> pId;

        if (findPayment(pId) != -1)
        {
            cout << "Payment ID Already Exists!\n";
            return;
        }

        cout << "Enter Member ID: ";
        cin >> mId;

        string memberName = memberSystem.getMemberName(mId);

        if (memberName == "Unknown")
        {
            cout << "Member Not Found! Add Member First.\n";
            return;
        }

        cout << "Enter Payment Amount: ";
        cin >> amount;

        if (amount <= 0)
        {
            cout << "Amount Must Be Greater Than Zero!\n";
            return;
        }

        cout << "Enter Payment Date (YYYY-MM-DD): ";
        cin >> date;

        cout << "Enter Payment Method (Cash/Bkash/Bank): ";
        cin >> ws;
        getline(cin, method);

        payments[count] = Payment(pId, mId, amount, date, method);
        count++;

        saveToFile();

        cout << "\nPayment Added Successfully!\n";
    }

    // 2. View All Payments
    void viewPayments()
    {
        if (count == 0)
        {
            cout << "\nNo Payment Records Found!\n";
            return;
        }

        cout << "\n================ ALL PAYMENTS ================\n";

        cout << left
             << setw(12) << "Payment ID"
             << setw(12) << "Member ID"
             << setw(20) << "Member Name"
             << setw(12) << "Amount"
             << setw(15) << "Date"
             << "Method" << endl;

        cout << string(85, '-') << endl;

        for (int i = 0; i < count; i++)
        {
            payments[i].display(
                memberSystem.getMemberName(
                    payments[i].getMemberId()
                )
            );
        }
    }

    // 3. Search Payment
    void searchPayment()
    {
        int id;

        cout << "\nEnter Payment ID: ";
        cin >> id;

        int index = findPayment(id);

        if (index == -1)
        {
            cout << "Payment Not Found!\n";
            return;
        }

        cout << "\nPayment Found:\n";

        payments[index].display(
            memberSystem.getMemberName(
                payments[index].getMemberId()
            )
        );
    }

    // 4. Update Payment
    void updatePayment()
    {
        int id;

        cout << "\nEnter Payment ID to Update: ";
        cin >> id;

        int index = findPayment(id);

        if (index == -1)
        {
            cout << "Payment Not Found!\n";
            return;
        }

        double amount;
        string date, method;

        cout << "Enter New Amount: ";
        cin >> amount;

        if (amount <= 0)
        {
            cout << "Amount Must Be Greater Than Zero!\n";
            return;
        }

        cout << "Enter New Date (YYYY-MM-DD): ";
        cin >> date;

        cout << "Enter New Payment Method: ";
        cin >> ws;
        getline(cin, method);

        payments[index].update(amount, date, method);

        saveToFile();

        cout << "Payment Updated Successfully!\n";
    }

    // 5. Delete Payment
    void deletePayment()
    {
        int id;

        cout << "\nEnter Payment ID to Delete: ";
        cin >> id;

        int index = findPayment(id);

        if (index == -1)
        {
            cout << "Payment Not Found!\n";
            return;
        }

        for (int i = index; i < count - 1; i++)
        {
            payments[i] = payments[i + 1];
        }

        count--;

        saveToFile();

        cout << "Payment Deleted Successfully!\n";
    }

    // 6. Individual Member Payment
    void individualMemberPayments()
    {
        int mId;
        bool found = false;
        double total = 0;

        cout << "\nEnter Member ID: ";
        cin >> mId;

        string memberName = memberSystem.getMemberName(mId);

        if (memberName == "Unknown")
        {
            cout << "Member Not Found!\n";
            return;
        }

        cout << "\nPayment History of " << memberName << endl;

        for (int i = 0; i < count; i++)
        {
            if (payments[i].getMemberId() == mId)
            {
                payments[i].display(memberName);
                total += payments[i].getAmount();
                found = true;
            }
        }

        if (!found)
        {
            cout << "No Payment Found for This Member!\n";
        }
        else
        {
            cout << "\nTotal Paid: " << fixed
                 << setprecision(2) << total << " Taka\n";
        }
    }

    // 7. Total Payment Collection
    void totalPaymentCollection()
    {
        double total = 0;

        for (int i = 0; i < count; i++)
        {
            total += payments[i].getAmount();
        }

        cout << "\nTotal Payment Collection: "
             << fixed << setprecision(2)
             << total << " Taka\n";
    }

    // 8. Monthly Payment Report
    void monthlyPaymentReport()
    {
        string month;
        double total = 0;
        bool found = false;

        cout << "\nEnter Month (YYYY-MM): ";
        cin >> month;

        cout << "\nPayment Report for " << month << endl;

        for (int i = 0; i < count; i++)
        {
            if (payments[i].getDate().substr(0, 7) == month)
            {
                payments[i].display(
                    memberSystem.getMemberName(
                        payments[i].getMemberId()
                    )
                );

                total += payments[i].getAmount();
                found = true;
            }
        }

        if (!found)
        {
            cout << "No Payment Records for This Month!\n";
        }
        else
        {
            cout << "\nMonthly Collection: "
                 << fixed << setprecision(2)
                 << total << " Taka\n";
        }
    }
//add
// Get Individual Member Total Payment
double getMemberTotalPayment(int memberId)
{
    double total = 0;

    for (int i = 0; i < count; i++)
    {
        if (payments[i].getMemberId() == memberId)
        {
            total += payments[i].getAmount();
        }
    }

    return total;
}
    // Payment Menu

    void menu()
    {
        int choice;

        do
        {
            cout << "\n========== PAYMENT MANAGEMENT ==========\n";
            cout << "1. Add Payment\n";
            cout << "2. View All Payments\n";
            cout << "3. Search Payment\n";
            cout << "4. Update Payment\n";
            cout << "5. Delete Payment\n";
            cout << "6. Individual Member Payment\n";
            cout << "7. Total Payment Collection\n";
            cout << "8. Monthly Payment Report\n";
            cout << "9. Back To Main Menu\n";

            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1: addPayment(); break;
                case 2: viewPayments(); break;
                case 3: searchPayment(); break;
                case 4: updatePayment(); break;
                case 5: deletePayment(); break;
                case 6: individualMemberPayments(); break;
                case 7: totalPaymentCollection(); break;
                case 8: monthlyPaymentReport(); break;
                case 9:
                    cout << "Returning To Main Menu...\n";
                    break;
                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 9);
    }
};

// ============== MEMBER ACCOUNT MANAGEMENT ==============

class MemberAccount
{
private:
    MemberManagement &memberSystem;
    MealManagement &mealSystem;
    PaymentManagement &paymentSystem;
    MealRateCalculation &rateSystem;

public:

    MemberAccount(
        MemberManagement &m,
        MealManagement &meal,
        PaymentManagement &p,
        MealRateCalculation &r
    )
        : memberSystem(m),
          mealSystem(meal),
          paymentSystem(p),
          rateSystem(r)
    {
    }

    // Individual Member Account
    void viewMemberAccount()
    {
        int memberId;

        cout << "\nEnter Member ID: ";
        cin >> memberId;

        string memberName =
            memberSystem.getMemberName(memberId);

        if (memberName == "Unknown")
        {
            cout << "\nMember Not Found!\n";
            return;
        }

        int totalMeals =
            mealSystem.getMemberTotalMeals(memberId);

        double mealRate =
            rateSystem.getCurrentMealRate();

        double totalMealCost =
            totalMeals * mealRate;

        double totalPayment =
            paymentSystem.getMemberTotalPayment(memberId);

        double due = 0;
        double advance = 0;

        if (totalMealCost > totalPayment)
        {
            due = totalMealCost - totalPayment;
        }
        else
        {
            advance = totalPayment - totalMealCost;
        }

        cout << fixed << setprecision(2);

        cout << "\n====================================\n";
        cout << "       MEMBER ACCOUNT DETAILS\n";
        cout << "====================================\n";

        cout << "Member ID       : " << memberId << endl;
        cout << "Member Name     : " << memberName << endl;

        cout << "------------------------------------\n";

        cout << "Total Meals     : "
             << totalMeals << endl;

        cout << "Meal Rate       : "
             << mealRate << " Taka\n";

        cout << "Total Meal Cost : "
             << totalMealCost << " Taka\n";

        cout << "Total Payment   : "
             << totalPayment << " Taka\n";

        cout << "------------------------------------\n";

        cout << "Due Amount      : "
             << due << " Taka\n";

        cout << "Advance Balance : "
             << advance << " Taka\n";

        cout << "====================================\n";
    }

    // Member Account Menu
    void menu()
    {
        int choice;

        do
        {
            cout << "\n====== MEMBER ACCOUNT MANAGEMENT ======\n";

            cout << "1. View Individual Member Account\n";
            cout << "2. Back To Main Menu\n";

            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1:
                    viewMemberAccount();
                    break;

                case 2:
                    cout << "Returning To Main Menu...\n";
                    break;

                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 2);
    }
};

// ============== SEARCH INFORMATION ==============

class SearchInformation
{
private:
    MemberManagement &memberSystem;
    MealManagement &mealSystem;
    GroceryManagement &grocerySystem;
    ExpenseManagement &expenseSystem;
    PaymentManagement &paymentSystem;

public:

    SearchInformation(
        MemberManagement &m,
        MealManagement &meal,
        GroceryManagement &g,
        ExpenseManagement &e,
        PaymentManagement &p
    )
        : memberSystem(m),
          mealSystem(meal),
          grocerySystem(g),
          expenseSystem(e),
          paymentSystem(p)
    {
    }

    //add



// main menu
    void menu()
    {
        int choice;

        do
        {
            cout << "\n========== SEARCH INFORMATION ==========\n";
            cout << "1. Search Member\n";
            cout << "2. Search Meal By Member ID\n";
            cout << "3. Search Grocery By ID\n";
            cout << "4. Search Expense By ID\n";
            cout << "5. Search Payment By ID\n";
            cout << "6. Back To Main Menu\n";

            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1:
                    memberSystem.search();
                    break;

                case 2:
                    mealSystem.searchMealByMember();
                    break;

                case 3:
                    grocerySystem.searchGroceryById();
                    break;

                case 4:
                    expenseSystem.searchExpenseById();
                    break;

                case 5:
                    paymentSystem.searchPayment();
                    break;

                case 6:
                    cout << "Returning To Main Menu...\n";
                    break;

                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 6);
    }
};
 // ============== MONTHLY REPORT MANAGEMENT ==============

class MonthlyReportManagement
{
private:
    MemberManagement &memberSystem;
    MealManagement &mealSystem;
    GroceryManagement &grocerySystem;
    ExpenseManagement &expenseSystem;
    PaymentManagement &paymentSystem;
    MealRateCalculation &rateSystem;

public:

    MonthlyReportManagement(
        MemberManagement &m,
        MealManagement &meal,
        GroceryManagement &g,
        ExpenseManagement &e,
        PaymentManagement &p,
        MealRateCalculation &r
    )
        : memberSystem(m),
          mealSystem(meal),
          grocerySystem(g),
          expenseSystem(e),
          paymentSystem(p),
          rateSystem(r)
    {
    }

    // 1. Member Report
    void memberReport()
    {
        cout << "\n========== MEMBER REPORT ==========\n";

        memberSystem.viewMembers();
    }

    // 2. Meal Report
    void mealReport()
    {
        cout << "\n========== MEAL REPORT ==========\n";

        mealSystem.monthlyReport();
    }

    // 3. Grocery Report
    void groceryReport()
    {
        cout << "\n========== GROCERY REPORT ==========\n";

        grocerySystem.monthlyReport();
    }

    // 4. Expense Report
    void expenseReport()
    {
        cout << "\n========== EXPENSE REPORT ==========\n";

        expenseSystem.monthlyReport();
    }

    // 5. Payment Report
    void paymentReport()
    {
        cout << "\n========== PAYMENT REPORT ==========\n";

        paymentSystem.monthlyPaymentReport();
    }

    // 6. Monthly Summary Report
    void monthlySummaryReport()
    {
        cout << "\n========== MONTHLY SUMMARY REPORT ==========\n";

        cout << fixed << setprecision(2);

        cout << "\nTotal Grocery Cost: "
             << grocerySystem.getTotalShoppingCost()
             << " Taka\n";

        cout << "Total Other Expense: "
             << expenseSystem.getTotalExpense()
             << " Taka\n";

        cout << "Total Meals: "
             << mealSystem.getTotalMeals()
             << endl;

        cout << "Total Payment Collection: ";

        paymentSystem.totalPaymentCollection();

        cout << "\nCurrent Meal Rate: "
             << rateSystem.getCurrentMealRate()
             << " Taka\n";
    }

    // Report Menu
    void menu()
    {
        int choice;

        do
        {
            cout << "\n========== MONTHLY REPORT MANAGEMENT ==========\n";

            cout << "1. Member Report\n";
            cout << "2. Meal Report\n";
            cout << "3. Grocery Report\n";
            cout << "4. Expense Report\n";
            cout << "5. Payment Report\n";
            cout << "6. Monthly Summary Report\n";
            cout << "7. Back To Main Menu\n";

            cout << "Enter Choice: ";
            cin >> choice;

            switch (choice)
            {
                case 1:
                    memberReport();
                    break;

                case 2:
                    mealReport();
                    break;

                case 3:
                    groceryReport();
                    break;

                case 4:
                    expenseReport();
                    break;

                case 5:
                    paymentReport();
                    break;

                case 6:
                    monthlySummaryReport();
                    break;

                case 7:
                    cout << "Returning To Main Menu...\n";
                    break;

                default:
                    cout << "Invalid Choice!\n";
            }

        } while (choice != 7);
    }
};
// ================= MAIN FUNCTION =================

int main()
{
    MemberManagement memberSystem;

    MealManagement mealSystem(memberSystem);

    GroceryManagement grocerySystem;

    ExpenseManagement expenseSystem;

    MealRateCalculation rateSystem
(
    grocerySystem,
    expenseSystem,
    mealSystem
);

    PaymentManagement paymentSystem(memberSystem);

    MemberAccount accountSystem(
    memberSystem,
    mealSystem,
    paymentSystem,
    rateSystem
);

SearchInformation searchSystem(
    memberSystem,
    mealSystem,
    grocerySystem,
    expenseSystem,
    paymentSystem
);

MonthlyReportManagement reportSystem
(
    memberSystem,
    mealSystem,
    grocerySystem,
    expenseSystem,
    paymentSystem,
    rateSystem
);
    int choice;

    do
    {
        cout << "\n====================================\n";
        cout << "     MESS MEAL MANAGEMENT SYSTEM\n";
        cout << "====================================\n";

        cout << "1. Member Management\n";
        cout << "2. Meal Management\n";
        cout << "3. Grocery and Shopping Management\n";
        cout << "4. Expense Management\n";
        cout << "5. Meal Rate Calculation\n";
        cout << "6. Payment Management\n";
        cout << "7. Member Account and Balance\n";
        cout << "8. Search Information\n";
        cout << "9. Generate Monthly Reports\n";
        cout << "10. Exit\n";

        cout << "\nEnter Your Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                memberSystem.menu();
                break;

            case 2:
                mealSystem.menu();
                break;

            case 3:
                grocerySystem.menu();
                break;

            case 4:
                expenseSystem.menu();
                break;

            case 5:
                rateSystem.menu();
                break;

            case 6:
                paymentSystem.menu();
                break;

            case 7:
                accountSystem.menu();
                break;

            case 8:
                searchSystem.menu();
                break;

            case 9:
                reportSystem.menu();
                break;

            case 10:
                cout << "Thank You For Using Our System!\n";
                break;

            default:
                cout << "Invalid Choice! Try Again.\n";
        }

    } while (choice != 10);

    return 0;
}
//mishkat_179
