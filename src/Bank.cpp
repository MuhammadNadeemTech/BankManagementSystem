// Bank.cpp
// The Bank class HAS customers, employees and one manager (composition).
// It controls all the menus and saves/loads data using file handling.

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef BANK_CPP
#define BANK_CPP

#include <iostream>
#include <iomanip>
#include <fstream>
#include "Customer.cpp"
#include "SavingsAccount.cpp"
#include "CurrentAccount.cpp"
#include "Manager.cpp"
#include "Utils.cpp"
using namespace std;

// The Bank class HAS customers, employees and one manager (composition).
// It controls all the menus and saves/loads data from a file.

const int MAX_CUSTOMERS = 100;
const int MAX_EMPLOYEES = 20;
const string DATA_FILE = "bankdata.txt";

class Bank
{
private:
    string bankName;
    Customer* customers[MAX_CUSTOMERS];
    int customerCount;
    Employee* employees[MAX_EMPLOYEES];
    int employeeCount;
    Manager* manager;
    int nextAccountNumber;
    int nextEmployeeId;

    // searching
    int findCustomerByAccount(int accNo) const;
    int findCustomerByUsername(string username) const;
    int findEmployeeById(int id) const;
    int findEmployeeByUsername(string username) const;
    bool usernameTaken(string username) const;

    // login
    void customerLogin();
    void employeeLogin();
    void managerLogin();

    // menus
    void customerMenu(Customer* c);
    void employeeMenu(Employee* e);
    void managerMenu(Manager* m);

    // customer features
    void transferMoney(Customer* c);
    void changePassword(Person* p);

    // employee features
    void openAccount();
    void viewAllCustomers() const;
    void searchCustomer() const;
    void cashDeposit();
    void cashWithdraw();
    void closeAccount();

    // manager features
    void addEmployee();
    void removeEmployee();
    void viewAllEmployees() const;
    void updateSalary();
    void runMonthlyUpdate();
    void bankReport() const;

    // file handling
    void saveData() const;
    bool loadData();
    void loadDemoData();

public:
    Bank(string name);
    ~Bank();
    void run();
};

// ---------------- Function definitions ----------------

// This file has all the menus and features of the bank.
// It also saves and loads data using file handling (fstream).

// =====================================================================
//                     CONSTRUCTOR & DESTRUCTOR
// =====================================================================

// Constructor: set everything to empty, then try to load saved data.
// If no saved file exists (first run), we create some demo data.
Bank::Bank(string name)
{
    bankName = name;
    customerCount = 0;
    employeeCount = 0;
    manager = NULL;
    nextAccountNumber = 1001;   // first account number
    nextEmployeeId = 1;         // first employee id

    for (int i = 0; i < MAX_CUSTOMERS; i++)
        customers[i] = NULL;
    for (int i = 0; i < MAX_EMPLOYEES; i++)
        employees[i] = NULL;

    if (!loadData())
    {
        loadDemoData();
        saveData();
    }
}

// Destructor: free all memory we created with "new"
Bank::~Bank()
{
    for (int i = 0; i < customerCount; i++)
        delete customers[i];
    for (int i = 0; i < employeeCount; i++)
        delete employees[i];
    delete manager;
}

// =====================================================================
//                         SEARCH FUNCTIONS
// Each function returns the index in the array, or -1 if not found.
// =====================================================================

int Bank::findCustomerByAccount(int accNo) const
{
    for (int i = 0; i < customerCount; i++)
        if (customers[i]->getAccount()->getAccountNumber() == accNo)
            return i;
    return -1;
}

int Bank::findCustomerByUsername(string username) const
{
    for (int i = 0; i < customerCount; i++)
        if (customers[i]->getUsername() == username)
            return i;
    return -1;
}

int Bank::findEmployeeById(int id) const
{
    for (int i = 0; i < employeeCount; i++)
        if (employees[i]->getEmployeeId() == id)
            return i;
    return -1;
}

int Bank::findEmployeeByUsername(string username) const
{
    for (int i = 0; i < employeeCount; i++)
        if (employees[i]->getUsername() == username)
            return i;
    return -1;
}

// A username must be unique in the whole bank
bool Bank::usernameTaken(string username) const
{
    if (findCustomerByUsername(username) != -1)
        return true;
    if (findEmployeeByUsername(username) != -1)
        return true;
    if (manager != NULL && manager->getUsername() == username)
        return true;
    return false;
}

// =====================================================================
//                            MAIN MENU
// =====================================================================

void Bank::run()
{
    while (true)
    {
        cout << "\n";
        printLine();
        cout << "          WELCOME TO " << bankName << endl;
        printLine();
        cout << "1. Customer Login\n";
        cout << "2. Employee Login\n";
        cout << "3. Manager Login\n";
        cout << "0. Exit\n";

        int choice = readInt("Enter your choice: ", 0, 3);

        if (choice == 1)
            customerLogin();
        else if (choice == 2)
            employeeLogin();
        else if (choice == 3)
            managerLogin();
        else
        {
            saveData();
            cout << "Data saved. Thank you for using " << bankName << "!\n";
            return;
        }
    }
}

// =====================================================================
//                              LOGIN
// User gets 3 tries. After that, he goes back to main menu.
// =====================================================================

void Bank::customerLogin()
{
    for (int attempt = 1; attempt <= 3; attempt++)
    {
        string user = readText("Username: ");
        string pass = readText("Password: ");

        int index = findCustomerByUsername(user);
        if (index != -1 && customers[index]->login(user, pass))
        {
            cout << "\nLogin successful! Welcome, " << customers[index]->getName() << ".\n";
            customerMenu(customers[index]);
            return;
        }
        cout << "Wrong username or password. Attempts left: " << 3 - attempt << endl;
    }
}

void Bank::employeeLogin()
{
    for (int attempt = 1; attempt <= 3; attempt++)
    {
        string user = readText("Username: ");
        string pass = readText("Password: ");

        int index = findEmployeeByUsername(user);
        if (index != -1 && employees[index]->login(user, pass))
        {
            cout << "\nLogin successful! Welcome, " << employees[index]->getName() << ".\n";
            employeeMenu(employees[index]);
            return;
        }
        cout << "Wrong username or password. Attempts left: " << 3 - attempt << endl;
    }
}

void Bank::managerLogin()
{
    for (int attempt = 1; attempt <= 3; attempt++)
    {
        string user = readText("Username: ");
        string pass = readText("Password: ");

        if (manager != NULL && manager->login(user, pass))
        {
            cout << "\nLogin successful! Welcome, " << manager->getName() << ".\n";
            managerMenu(manager);
            return;
        }
        cout << "Wrong username or password. Attempts left: " << 3 - attempt << endl;
    }
}

// =====================================================================
//                          CUSTOMER MENU
// =====================================================================

void Bank::customerMenu(Customer* c)
{
    Account* acc = c->getAccount();

    while (true)
    {
        cout << "\n";
        printLine();
        cout << "  CUSTOMER MENU  (" << c->getName() << ")\n";
        printLine();
        cout << "1. View My Details\n";
        cout << "2. Check Balance\n";
        cout << "3. Deposit Money\n";
        cout << "4. Withdraw Money\n";
        cout << "5. Transfer Money\n";
        cout << "6. Transaction History\n";
        cout << "7. Account Rules\n";
        cout << "8. Change Password\n";
        cout << "0. Logout\n";

        int choice = readInt("Enter your choice: ", 0, 8);

        if (choice == 0)
        {
            saveData();
            cout << "Logged out.\n";
            return;
        }

        switch (choice)
        {
        case 1:
            c->displayInfo();   // polymorphism: Customer's version runs
            break;

        case 2:
            cout << "Current Balance: Rs. " << fixed << setprecision(2) << acc->getBalance() << endl;
            break;

        case 3:
        {
            double amount = readAmount("Enter amount to deposit: Rs. ");
            if (acc->deposit(amount))
                cout << "Deposit successful. New balance: Rs. " << fixed << setprecision(2) << acc->getBalance() << endl;
            else
                cout << "Deposit failed.\n";
            break;
        }

        case 4:
        {
            double amount = readAmount("Enter amount to withdraw: Rs. ");
            // withdraw() calls canWithdraw(), which is different for Savings and Current
            if (acc->withdraw(amount))
                cout << "Please collect your cash. New balance: Rs. " << fixed << setprecision(2) << acc->getBalance() << endl;
            else
            {
                cout << "Withdraw failed! Not enough balance for this account type.\n";
                acc->displayRules();
            }
            break;
        }

        case 5:
            transferMoney(c);
            break;

        case 6:
            acc->showHistory();
            break;

        case 7:
            acc->displayRules();
            break;

        case 8:
            changePassword(c);
            break;
        }
        pressEnter();
    }
}

// Send money from the logged-in customer to another account
void Bank::transferMoney(Customer* c)
{
    int toAccNo = readInt("Enter receiver account number: ", 1, 999999);
    int index = findCustomerByAccount(toAccNo);

    if (index == -1)
    {
        cout << "Account not found.\n";
        return;
    }
    if (customers[index] == c)
    {
        cout << "You can not transfer money to your own account.\n";
        return;
    }

    cout << "Receiver: " << customers[index]->getName() << endl;
    double amount = readAmount("Enter amount to transfer: Rs. ");

    Account* from = c->getAccount();
    Account* to = customers[index]->getAccount();

    // first take money out, then put it in the other account
    if (from->withdraw(amount, "Transfer to " + to_string(to->getAccountNumber())))
    {
        to->deposit(amount, "Transfer from " + to_string(from->getAccountNumber()));
        cout << "Transfer successful. Your new balance: Rs. "
             << fixed << setprecision(2) << from->getBalance() << endl;
    }
    else
    {
        cout << "Transfer failed! Not enough balance.\n";
    }
}

// Works for ANY person (Customer, Employee, Manager) because it takes Person*
void Bank::changePassword(Person* p)
{
    string oldPass = readText("Enter old password: ");
    string newPass = readText("Enter new password (min 4 characters): ");

    if (p->changePassword(oldPass, newPass))
        cout << "Password changed successfully.\n";
    else
        cout << "Failed! Old password is wrong or new password is too short.\n";
}

// =====================================================================
//                          EMPLOYEE MENU
// =====================================================================

void Bank::employeeMenu(Employee* e)
{
    while (true)
    {
        cout << "\n";
        printLine();
        cout << "  EMPLOYEE MENU  (" << e->getName() << ")\n";
        printLine();
        cout << "1. Open New Customer Account\n";
        cout << "2. View All Customers\n";
        cout << "3. Search Customer\n";
        cout << "4. Cash Deposit (at counter)\n";
        cout << "5. Cash Withdraw (at counter)\n";
        cout << "6. Close Customer Account\n";
        cout << "7. Change Password\n";
        cout << "0. Logout\n";

        int choice = readInt("Enter your choice: ", 0, 7);

        if (choice == 0)
        {
            saveData();
            cout << "Logged out.\n";
            return;
        }

        switch (choice)
        {
        case 1: openAccount(); break;
        case 2: viewAllCustomers(); break;
        case 3: searchCustomer(); break;
        case 4: cashDeposit(); break;
        case 5: cashWithdraw(); break;
        case 6: closeAccount(); break;
        case 7: changePassword(e); break;
        }
        pressEnter();
    }
}

// Create a new customer with a Savings or Current account
void Bank::openAccount()
{
    if (customerCount >= MAX_CUSTOMERS)
    {
        cout << "Bank is full. Can not add more customers.\n";
        return;
    }

    cout << "\n--- Open New Account ---\n";
    string name = readText("Full name: ");
    string cnic = readText("CNIC (e.g. 35202-1234567-1): ");
    string phone = readText("Phone: ");

    string username = readText("Choose username: ");
    while (usernameTaken(username))
    {
        cout << "This username is already taken.\n";
        username = readText("Choose another username: ");
    }
    string password = readText("Choose password: ");

    cout << "Account Type:\n1. Savings\n2. Current\n";
    int type = readInt("Enter type: ", 1, 2);

    // Here we decide the object type at runtime.
    // Account* pointer can point to Savings OR Current (polymorphism).
    Account* acc;
    if (type == 1)
        acc = new SavingsAccount(nextAccountNumber);
    else
        acc = new CurrentAccount(nextAccountNumber);

    double minimum = 0;
    if (type == 1)
        minimum = SavingsAccount::getMinBalance();

    double opening = readAmount("Opening deposit: Rs. ");
    while (opening < minimum)
    {
        cout << "Savings account needs at least Rs. " << minimum << " to open.\n";
        opening = readAmount("Opening deposit: Rs. ");
    }
    acc->deposit(opening, "Opening Deposit");

    customers[customerCount] = new Customer(name, cnic, phone, username, password, acc);
    customerCount++;
    nextAccountNumber++;

    cout << "\nAccount opened successfully!\n";
    cout << "Account Number: " << acc->getAccountNumber() << endl;
    saveData();
}

void Bank::viewAllCustomers() const
{
    cout << "\n------------------------- All Customers -------------------------\n";
    if (customerCount == 0)
    {
        cout << "No customers found.\n";
        return;
    }
    cout << left << setw(8) << "Acc #"
         << setw(22) << "Name"
         << setw(18) << "CNIC"
         << setw(10) << "Type"
         << right << setw(14) << "Balance" << endl;
    cout << "-----------------------------------------------------------------\n";

    for (int i = 0; i < customerCount; i++)
    {
        Account* acc = customers[i]->getAccount();
        cout << left << setw(8) << acc->getAccountNumber()
             << setw(22) << customers[i]->getName()
             << setw(18) << customers[i]->getCnic()
             << setw(10) << acc->getType()
             << right << setw(14) << fixed << setprecision(2) << acc->getBalance() << endl;
    }
}

void Bank::searchCustomer() const
{
    int accNo = readInt("Enter account number: ", 1, 999999);
    int index = findCustomerByAccount(accNo);

    if (index == -1)
        cout << "Customer not found.\n";
    else
    {
        customers[index]->displayInfo();
        customers[index]->getAccount()->showHistory();
    }
}

// Customer comes to the bank counter and gives cash to the employee
void Bank::cashDeposit()
{
    int accNo = readInt("Enter account number: ", 1, 999999);
    int index = findCustomerByAccount(accNo);
    if (index == -1)
    {
        cout << "Customer not found.\n";
        return;
    }

    cout << "Customer: " << customers[index]->getName() << endl;
    double amount = readAmount("Enter amount: Rs. ");
    Account* acc = customers[index]->getAccount();

    if (acc->deposit(amount, "Cash Deposit (Counter)"))
        cout << "Deposit successful. New balance: Rs. " << fixed << setprecision(2) << acc->getBalance() << endl;
    saveData();
}

void Bank::cashWithdraw()
{
    int accNo = readInt("Enter account number: ", 1, 999999);
    int index = findCustomerByAccount(accNo);
    if (index == -1)
    {
        cout << "Customer not found.\n";
        return;
    }

    cout << "Customer: " << customers[index]->getName() << endl;
    double amount = readAmount("Enter amount: Rs. ");
    Account* acc = customers[index]->getAccount();

    if (acc->withdraw(amount, "Cash Withdraw (Counter)"))
        cout << "Withdraw successful. New balance: Rs. " << fixed << setprecision(2) << acc->getBalance() << endl;
    else
    {
        cout << "Withdraw failed! Not enough balance.\n";
        acc->displayRules();
    }
    saveData();
}

// Remove a customer from the array and free its memory
void Bank::closeAccount()
{
    int accNo = readInt("Enter account number to close: ", 1, 999999);
    int index = findCustomerByAccount(accNo);
    if (index == -1)
    {
        cout << "Customer not found.\n";
        return;
    }

    Account* acc = customers[index]->getAccount();
    if (acc->getBalance() < 0)
    {
        cout << "Can not close account. Customer must first pay overdraft of Rs. "
             << -acc->getBalance() << endl;
        return;
    }

    cout << "Customer: " << customers[index]->getName()
         << " | Balance to return: Rs. " << fixed << setprecision(2) << acc->getBalance() << endl;
    int confirm = readInt("Are you sure? (1 = Yes, 0 = No): ", 0, 1);
    if (confirm == 0)
    {
        cout << "Cancelled.\n";
        return;
    }

    delete customers[index];   // this also deletes the account (see ~Customer)

    // shift all customers after this one to the left
    for (int i = index; i < customerCount - 1; i++)
        customers[i] = customers[i + 1];
    customers[customerCount - 1] = NULL;
    customerCount--;

    cout << "Account closed successfully.\n";
    saveData();
}

// =====================================================================
//                          MANAGER MENU
// Manager is also an Employee, so he can do employee work too.
// =====================================================================

void Bank::managerMenu(Manager* m)
{
    while (true)
    {
        cout << "\n";
        printLine();
        cout << "  MANAGER MENU  (" << m->getName() << ")\n";
        printLine();
        cout << "1. View My Details\n";
        cout << "2. Add Employee\n";
        cout << "3. Remove Employee\n";
        cout << "4. View All Employees\n";
        cout << "5. Update Employee Salary\n";
        cout << "6. View All Customers\n";
        cout << "7. Run Monthly Update (profit / fees)\n";
        cout << "8. Bank Report\n";
        cout << "9. Go to Employee Menu\n";
        cout << "10. Change Password\n";
        cout << "0. Logout\n";

        int choice = readInt("Enter your choice: ", 0, 10);

        if (choice == 0)
        {
            saveData();
            cout << "Logged out.\n";
            return;
        }

        switch (choice)
        {
        case 1: m->displayInfo(); break;
        case 2: addEmployee(); break;
        case 3: removeEmployee(); break;
        case 4: viewAllEmployees(); break;
        case 5: updateSalary(); break;
        case 6: viewAllCustomers(); break;
        case 7: runMonthlyUpdate(); break;
        case 8: bankReport(); break;
        case 9: employeeMenu(m); continue;   // Manager* works as Employee* (inheritance)
        case 10: changePassword(m); break;
        }
        pressEnter();
    }
}

void Bank::addEmployee()
{
    if (employeeCount >= MAX_EMPLOYEES)
    {
        cout << "Can not add more employees.\n";
        return;
    }

    cout << "\n--- Add New Employee ---\n";
    string name = readText("Full name: ");
    string cnic = readText("CNIC: ");
    string phone = readText("Phone: ");

    string username = readText("Username: ");
    while (usernameTaken(username))
    {
        cout << "This username is already taken.\n";
        username = readText("Choose another username: ");
    }
    string password = readText("Password: ");
    double salary = readAmount("Salary: Rs. ");

    employees[employeeCount] = new Employee(name, cnic, phone, username, password, nextEmployeeId, salary);
    employeeCount++;

    cout << "Employee added. Employee ID: " << nextEmployeeId << endl;
    nextEmployeeId++;
    saveData();
}

void Bank::removeEmployee()
{
    viewAllEmployees();
    if (employeeCount == 0)
        return;

    int id = readInt("Enter employee ID to remove: ", 1, 99999);
    int index = findEmployeeById(id);
    if (index == -1)
    {
        cout << "Employee not found.\n";
        return;
    }

    delete employees[index];
    for (int i = index; i < employeeCount - 1; i++)
        employees[i] = employees[i + 1];
    employees[employeeCount - 1] = NULL;
    employeeCount--;

    cout << "Employee removed.\n";
    saveData();
}

void Bank::viewAllEmployees() const
{
    cout << "\n------------------------- All Employees -------------------------\n";
    if (employeeCount == 0)
    {
        cout << "No employees found.\n";
        return;
    }
    cout << left << setw(8) << "ID"
         << setw(22) << "Name"
         << setw(18) << "CNIC"
         << setw(14) << "Username"
         << right << setw(12) << "Salary" << endl;
    cout << "-----------------------------------------------------------------\n";

    for (int i = 0; i < employeeCount; i++)
        employees[i]->displayInfo();   // polymorphism: Employee's version runs
}

void Bank::updateSalary()
{
    int id = readInt("Enter employee ID: ", 1, 99999);
    int index = findEmployeeById(id);
    if (index == -1)
    {
        cout << "Employee not found.\n";
        return;
    }
    double salary = readAmount("Enter new salary: Rs. ");
    employees[index]->setSalary(salary);
    cout << "Salary updated.\n";
    saveData();
}

// Savings accounts get profit, Current accounts pay a fee.
// Same function call, different behaviour = polymorphism.
void Bank::runMonthlyUpdate()
{
    for (int i = 0; i < customerCount; i++)
        customers[i]->getAccount()->monthlyUpdate();

    cout << "Monthly update done for " << customerCount << " accounts.\n";
    cout << "(Savings: profit added, Current: maintenance fee charged)\n";
    saveData();
}

void Bank::bankReport() const
{
    double totalMoney = 0;
    int savings = 0, current = 0;

    for (int i = 0; i < customerCount; i++)
    {
        Account* acc = customers[i]->getAccount();
        totalMoney += acc->getBalance();
        if (acc->getType() == "Savings")
            savings++;
        else
            current++;
    }

    double totalSalary = 0;
    for (int i = 0; i < employeeCount; i++)
        totalSalary += employees[i]->getSalary();

    cout << "\n---------- " << bankName << " REPORT ----------\n";
    cout << "Total Customers     : " << customerCount << endl;
    cout << "  Savings Accounts  : " << savings << endl;
    cout << "  Current Accounts  : " << current << endl;
    cout << "Total Employees     : " << employeeCount << endl;
    cout << fixed << setprecision(2);
    cout << "Total Money in Bank : Rs. " << totalMoney << endl;
    cout << "Monthly Salary Cost : Rs. " << totalSalary << endl;
}

// =====================================================================
//                          FILE HANDLING
// Every value is written on its own line, so names with spaces work.
// File order:
//   nextAccountNumber, nextEmployeeId
//   manager data
//   employee count, then each employee
//   customer count, then each customer + account + transactions
// =====================================================================

// Helper: read one full line and convert to number
static int lineToInt(ifstream& in)
{
    string s;
    getline(in, s);
    return stoi(s);
}

static double lineToDouble(ifstream& in)
{
    string s;
    getline(in, s);
    return stod(s);
}

static string lineToText(ifstream& in)
{
    string s;
    getline(in, s);
    return s;
}

void Bank::saveData() const
{
    ofstream out(DATA_FILE.c_str());
    if (!out)
    {
        cout << "Error: could not save data!\n";
        return;
    }

    out << nextAccountNumber << "\n" << nextEmployeeId << "\n";

    // manager
    out << manager->getName() << "\n" << manager->getCnic() << "\n"
        << manager->getPhone() << "\n" << manager->getUsername() << "\n"
        << manager->getPassword() << "\n" << manager->getEmployeeId() << "\n"
        << manager->getSalary() << "\n";

    // employees
    out << employeeCount << "\n";
    for (int i = 0; i < employeeCount; i++)
    {
        Employee* e = employees[i];
        out << e->getName() << "\n" << e->getCnic() << "\n" << e->getPhone() << "\n"
            << e->getUsername() << "\n" << e->getPassword() << "\n"
            << e->getEmployeeId() << "\n" << e->getSalary() << "\n";
    }

    // customers
    out << customerCount << "\n";
    for (int i = 0; i < customerCount; i++)
    {
        Customer* c = customers[i];
        Account* acc = c->getAccount();

        out << c->getName() << "\n" << c->getCnic() << "\n" << c->getPhone() << "\n"
            << c->getUsername() << "\n" << c->getPassword() << "\n";
        out << acc->getType() << "\n" << acc->getAccountNumber() << "\n"
            << acc->getBalance() << "\n";

        // transactions of this account
        out << acc->getTransactionCount() << "\n";
        for (int t = 0; t < acc->getTransactionCount(); t++)
        {
            Transaction tr = acc->getTransaction(t);
            out << tr.getType() << "\n" << tr.getAmount() << "\n" << tr.getBalanceAfter() << "\n";
        }
    }

    out.close();
}

// Returns false if file does not exist or is broken
bool Bank::loadData()
{
    ifstream in(DATA_FILE.c_str());
    if (!in)
        return false;

    try
    {
        nextAccountNumber = lineToInt(in);
        nextEmployeeId = lineToInt(in);

        // manager
        string name = lineToText(in);
        string cnic = lineToText(in);
        string phone = lineToText(in);
        string user = lineToText(in);
        string pass = lineToText(in);
        int id = lineToInt(in);
        double salary = lineToDouble(in);
        manager = new Manager(name, cnic, phone, user, pass, id, salary);

        // employees
        int count = lineToInt(in);
        for (int i = 0; i < count && i < MAX_EMPLOYEES; i++)
        {
            name = lineToText(in);
            cnic = lineToText(in);
            phone = lineToText(in);
            user = lineToText(in);
            pass = lineToText(in);
            id = lineToInt(in);
            salary = lineToDouble(in);
            employees[employeeCount] = new Employee(name, cnic, phone, user, pass, id, salary);
            employeeCount++;
        }

        // customers
        count = lineToInt(in);
        for (int i = 0; i < count && i < MAX_CUSTOMERS; i++)
        {
            name = lineToText(in);
            cnic = lineToText(in);
            phone = lineToText(in);
            user = lineToText(in);
            pass = lineToText(in);

            string type = lineToText(in);
            int accNo = lineToInt(in);
            double balance = lineToDouble(in);

            Account* acc;
            if (type == "Savings")
                acc = new SavingsAccount(accNo);
            else
                acc = new CurrentAccount(accNo);
            acc->restoreBalance(balance);

            int tCount = lineToInt(in);
            for (int t = 0; t < tCount; t++)
            {
                string tType = lineToText(in);
                double amount = lineToDouble(in);
                double after = lineToDouble(in);
                acc->restoreTransaction(Transaction(tType, amount, after));
            }

            customers[customerCount] = new Customer(name, cnic, phone, user, pass, acc);
            customerCount++;
        }
    }
    catch (...)
    {
        // file is damaged -> clean up and start fresh with demo data
        cout << "Warning: data file is damaged. Starting with demo data.\n";
        for (int i = 0; i < customerCount; i++)
            delete customers[i];
        for (int i = 0; i < employeeCount; i++)
            delete employees[i];
        delete manager;
        manager = NULL;
        customerCount = 0;
        employeeCount = 0;
        nextAccountNumber = 1001;
        nextEmployeeId = 1;
        return false;
    }

    in.close();
    return true;
}

// Runs only on the very first start, so the program has some data to test with
void Bank::loadDemoData()
{
    manager = new Manager("Ahmed Raza", "35202-1111111-1", "0300-1111111",
                          "admin", "admin123", nextEmployeeId++, 250000);

    employees[employeeCount++] = new Employee("Sara Khan", "35202-2222222-2", "0300-2222222",
                                              "sara", "sara123", nextEmployeeId++, 90000);

    Account* a1 = new SavingsAccount(nextAccountNumber++);
    a1->deposit(50000, "Opening Deposit");
    customers[customerCount++] = new Customer("Ali Hassan", "35202-3333333-3", "0300-3333333",
                                              "ali", "ali123", a1);

    Account* a2 = new CurrentAccount(nextAccountNumber++);
    a2->deposit(20000, "Opening Deposit");
    customers[customerCount++] = new Customer("Fatima Noor", "35202-4444444-4", "0300-4444444",
                                              "fatima", "fatima123", a2);
}

#endif
