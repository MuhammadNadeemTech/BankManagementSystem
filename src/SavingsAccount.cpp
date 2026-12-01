// SavingsAccount.cpp
// Savings Account IS-A Account.
// Rule: must keep minimum balance. Gets monthly profit.

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef SAVINGS_ACCOUNT_CPP
#define SAVINGS_ACCOUNT_CPP

#include "Account.cpp"
using namespace std;

class SavingsAccount : public Account
{
private:
    static const double MIN_BALANCE;
    static const double PROFIT_RATE;   // monthly profit

public:
    SavingsAccount(int accountNumber);

    bool canWithdraw(double amount) const;
    string getType() const;
    void monthlyUpdate();
    void displayRules() const;

    static double getMinBalance();
};

// ---------------- Function definitions ----------------

// ======================= SavingsAccount =======================

const double SavingsAccount::MIN_BALANCE = 1000;
const double SavingsAccount::PROFIT_RATE = 0.01;   // 1% per month

SavingsAccount::SavingsAccount(int accountNumber) : Account(accountNumber)
{
}

bool SavingsAccount::canWithdraw(double amount) const
{
    // must keep minimum balance
    return (balance - amount >= MIN_BALANCE);
}

string SavingsAccount::getType() const
{
    return "Savings";
}

void SavingsAccount::monthlyUpdate()
{
    double profit = balance * PROFIT_RATE;
    if (profit > 0)
        deposit(profit, "Monthly Profit");
}

void SavingsAccount::displayRules() const
{
    cout << "Savings Account: minimum balance Rs. " << MIN_BALANCE
         << ", monthly profit " << PROFIT_RATE * 100 << "%\n";
}

double SavingsAccount::getMinBalance()
{
    return MIN_BALANCE;
}

#endif
