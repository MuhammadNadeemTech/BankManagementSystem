// Customer.cpp
// Customer IS-A Person (inheritance) and HAS-A Account (composition).

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef CUSTOMER_CPP
#define CUSTOMER_CPP

#include <iostream>
#include <iomanip>
#include "Person.cpp"
#include "Account.cpp"
using namespace std;

// Customer IS-A Person (inheritance) and HAS-A Account (composition).

class Customer : public Person
{
private:
    Account* account;   // Savings or Current (decided at runtime)

public:
    Customer(string name, string cnic, string phone, string username, string password, Account* account);
    ~Customer();

    Account* getAccount() const;

    void displayInfo() const;
    string getRole() const;
};

// ---------------- Function definitions ----------------

Customer::Customer(string name, string cnic, string phone, string username, string password, Account* account)
    : Person(name, cnic, phone, username, password)
{
    this->account = account;
}

Customer::~Customer()
{
    // customer owns the account, so customer deletes it
    delete account;
    account = NULL;
}

Account* Customer::getAccount() const
{
    return account;
}

void Customer::displayInfo() const
{
    cout << "\n---------- Customer Details ----------\n";
    cout << "Name           : " << name << endl;
    cout << "CNIC           : " << cnic << endl;
    cout << "Phone          : " << phone << endl;
    cout << "Username       : " << username << endl;
    cout << "Account Number : " << account->getAccountNumber() << endl;
    cout << "Account Type   : " << account->getType() << endl;
    cout << "Balance        : Rs. " << fixed << setprecision(2) << account->getBalance() << endl;
}

string Customer::getRole() const
{
    return "Customer";
}

#endif
