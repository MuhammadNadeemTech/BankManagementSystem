// Transaction.cpp
// One record in an account's history (deposit, withdraw, transfer etc.)

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef TRANSACTION_CPP
#define TRANSACTION_CPP

#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// One record in an account's history (deposit, withdraw, transfer etc.)

class Transaction
{
private:
    string type;
    double amount;
    double balanceAfter;

public:
    Transaction();
    Transaction(string type, double amount, double balanceAfter);

    string getType() const;
    double getAmount() const;
    double getBalanceAfter() const;

    void display() const;
};

// ---------------- Function definitions ----------------

Transaction::Transaction()
{
    type = "";
    amount = 0;
    balanceAfter = 0;
}

Transaction::Transaction(string type, double amount, double balanceAfter)
{
    this->type = type;
    this->amount = amount;
    this->balanceAfter = balanceAfter;
}

string Transaction::getType() const { return type; }
double Transaction::getAmount() const { return amount; }
double Transaction::getBalanceAfter() const { return balanceAfter; }

void Transaction::display() const
{
    cout << left << setw(28) << type
         << right << setw(12) << fixed << setprecision(2) << amount
         << setw(14) << balanceAfter << endl;
}

#endif
