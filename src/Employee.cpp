// Employee.cpp
// Employee IS-A Person. Employee works at the bank counter.

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef EMPLOYEE_CPP
#define EMPLOYEE_CPP

#include <iostream>
#include <iomanip>
#include "Person.cpp"
using namespace std;

// Employee IS-A Person. Manager IS-A Employee (multilevel inheritance).

class Employee : public Person
{
protected:
    int employeeId;
    double salary;

public:
    Employee(string name, string cnic, string phone, string username, string password, int employeeId, double salary);
    virtual ~Employee();

    int getEmployeeId() const;
    double getSalary() const;
    void setSalary(double salary);

    virtual void displayInfo() const;
    virtual string getRole() const;
};

// ---------------- Function definitions ----------------

// ======================= Employee =======================

Employee::Employee(string name, string cnic, string phone, string username, string password, int employeeId, double salary)
    : Person(name, cnic, phone, username, password)
{
    this->employeeId = employeeId;
    this->salary = salary;
}

Employee::~Employee()
{
}

int Employee::getEmployeeId() const { return employeeId; }
double Employee::getSalary() const { return salary; }

void Employee::setSalary(double salary)
{
    if (salary > 0)
        this->salary = salary;
}

void Employee::displayInfo() const
{
    cout << left << setw(8) << employeeId
         << setw(22) << name
         << setw(18) << cnic
         << setw(14) << username
         << right << fixed << setprecision(2) << setw(12) << salary << endl;
}

string Employee::getRole() const
{
    return "Employee";
}

#endif
