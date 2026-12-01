// Account.cpp
// Abstract Account class. SavingsAccount and CurrentAccount inherit from it.
// Each child class has its own rule for withdrawing money (polymorphism).

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef ACCOUNT_CPP
#define ACCOUNT_CPP

#include <iostream>
#include <iomanip>
#include <string>
#include "Transaction.cpp"
using namespace std;

// Abstract Account class + two child classes: SavingsAccount and CurrentAccount.
// Each child has its own rule for withdrawing money (polymorphism).

const int MAX_TRANSACTIONS = 50;

class Account
{
protected:
    int accountNumber;
    double balance;
    Transaction history[MAX_TRANSACTIONS];   // composition: account HAS transactions
    int transactionCount;

    void addTransaction(string type, double amount);

public:
    Account(int accountNumber);
    virtual ~Account();

    bool deposit(double amount, string note = "Deposit");
    bool withdraw(double amount, string note = "Withdraw");

    int getAccountNumber() const;
    double getBalance() const;
    int getTransactionCount() const;
    Transaction getTransaction(int index) const;

    void showHistory() const;

    // used only when loading data from file
    void restoreBalance(double amount);
    void restoreTransaction(Transaction t);

    // pure virtual functions
    virtual bool canWithdraw(double amount) const = 0;
    virtual string getType() const = 0;
    virtual void monthlyUpdate() = 0;
    virtual void displayRules() const = 0;
};

// ---------------- Function definitions ----------------

// ======================= Account =======================

Account::Account(int accountNumber)
{
    this->accountNumber = accountNumber;
    balance = 0;
    transactionCount = 0;
}

Account::~Account()
{
}

void Account::addTransaction(string type, double amount)
{
    // if history is full, remove the oldest record (shift left)
    if (transactionCount == MAX_TRANSACTIONS)
    {
        for (int i = 0; i < MAX_TRANSACTIONS - 1; i++)
            history[i] = history[i + 1];
        transactionCount--;
    }
    history[transactionCount] = Transaction(type, amount, balance);
    transactionCount++;
}

bool Account::deposit(double amount, string note)
{
    if (amount <= 0)
        return false;
    balance += amount;
    addTransaction(note, amount);
    return true;
}

bool Account::withdraw(double amount, string note)
{
    if (amount <= 0)
        return false;
    if (!canWithdraw(amount))      // virtual call -> child decides the rule
        return false;
    balance -= amount;
    addTransaction(note, -amount);
    return true;
}

int Account::getAccountNumber() const { return accountNumber; }
double Account::getBalance() const { return balance; }
int Account::getTransactionCount() const { return transactionCount; }

Transaction Account::getTransaction(int index) const
{
    return history[index];
}

void Account::showHistory() const
{
    cout << "\n---------- Transaction History (Acc # " << accountNumber << ") ----------\n";
    if (transactionCount == 0)
    {
        cout << "No transactions yet.\n";
        return;
    }
    cout << left << setw(28) << "Type"
         << right << setw(12) << "Amount"
         << setw(14) << "Balance" << endl;
    cout << "------------------------------------------------------\n";
    for (int i = 0; i < transactionCount; i++)
        history[i].display();
}

void Account::restoreBalance(double amount)
{
    balance = amount;
}

void Account::restoreTransaction(Transaction t)
{
    if (transactionCount < MAX_TRANSACTIONS)
    {
        history[transactionCount] = t;
        transactionCount++;
    }
}

#endif
