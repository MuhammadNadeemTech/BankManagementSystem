// Manager.cpp
// Manager IS-A Employee (multilevel inheritance: Person -> Employee -> Manager).

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef MANAGER_CPP
#define MANAGER_CPP

#include "Employee.cpp"
using namespace std;

class Manager : public Employee
{
public:
    Manager(string name, string cnic, string phone, string username, string password, int employeeId, double salary);

    void displayInfo() const;   // overriding
    string getRole() const;     // overriding
};

// ---------------- Function definitions ----------------

// ======================= Manager =======================

Manager::Manager(string name, string cnic, string phone, string username, string password, int employeeId, double salary)
    : Employee(name, cnic, phone, username, password, employeeId, salary)
{
}

void Manager::displayInfo() const
{
    cout << "\n---------- Manager Details ----------\n";
    cout << "ID       : " << employeeId << endl;
    cout << "Name     : " << name << endl;
    cout << "CNIC     : " << cnic << endl;
    cout << "Phone    : " << phone << endl;
    cout << "Username : " << username << endl;
    cout << "Salary   : Rs. " << fixed << setprecision(2) << salary << endl;
}

string Manager::getRole() const
{
    return "Manager";
}

#endif
