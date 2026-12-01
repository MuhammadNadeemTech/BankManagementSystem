// CurrentAccount.cpp
// Current Account IS-A Account.
// Rule: balance can go negative (overdraft). Monthly fee is charged.

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef CURRENT_ACCOUNT_CPP
#define CURRENT_ACCOUNT_CPP

#include "Account.cpp"
using namespace std;

class CurrentAccount : public Account
{
private:
    static const double OVERDRAFT_LIMIT;
    static const double MONTHLY_FEE;

public:
    CurrentAccount(int accountNumber);

    bool canWithdraw(double amount) const;
    string getType() const;
    void monthlyUpdate();
    void displayRules() const;
};

// ---------------- Function definitions ----------------

// ======================= CurrentAccount =======================

const double CurrentAccount::OVERDRAFT_LIMIT = 5000;
const double CurrentAccount::MONTHLY_FEE = 100;

CurrentAccount::CurrentAccount(int accountNumber) : Account(accountNumber)
{
}

bool CurrentAccount::canWithdraw(double amount) const
{
    // balance can go negative up to overdraft limit
    return (balance - amount >= -OVERDRAFT_LIMIT);
}

string CurrentAccount::getType() const
{
    return "Current";
}

void CurrentAccount::monthlyUpdate()
{
    // fee is charged directly (it is allowed to use overdraft)
    balance -= MONTHLY_FEE;
    addTransaction("Maintenance Fee", -MONTHLY_FEE);
}

void CurrentAccount::displayRules() const
{
    cout << "Current Account: overdraft allowed up to Rs. " << OVERDRAFT_LIMIT
         << ", monthly fee Rs. " << MONTHLY_FEE << "\n";
}

#endif
