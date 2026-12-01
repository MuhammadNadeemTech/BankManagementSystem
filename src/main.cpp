// main.cpp
// ------------------------------------------------------------
//  Bank Management System  (OOP Semester Project, May 2023)
//  Language : C++
//  Concepts : Classes, Inheritance, Polymorphism, Abstraction,
//             Composition, Dynamic Memory, File Handling
// ------------------------------------------------------------
//
//  Class structure:
//
//      Person (abstract)
//        |-- Customer   ----has-a---->  Account (abstract)
//        |                                 |-- SavingsAccount
//        |                                 |-- CurrentAccount
//        |                              Account has-many Transaction
//        |-- Employee
//              |-- Manager
//
//      Bank has-many Customers, has-many Employees, has-one Manager
//
// ------------------------------------------------------------

// We only include Bank.cpp here. Bank.cpp includes all the other class files.
#include "Bank.cpp"

int main()
{
    // Creating the bank object loads old data from bankdata.txt
    Bank bank("FAST NATIONAL BANK");

    // Start the main menu loop
    bank.run();

    return 0;
}
