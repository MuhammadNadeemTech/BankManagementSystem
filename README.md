# 🏦 Bank Management System (C++ OOP)

A menu-driven console banking system written in **C++**, built as an
**Object Oriented Programming** semester project (May 2023).

It has three types of users (**Customer, Employee, Manager**), each with its
own login and menu. All data is saved to a text file, so nothing is lost when
the program closes.

---

## ✨ Features

### 👤 Customer
- Login with username and password (3 attempts)
- View account details and check balance
- Deposit and withdraw money
- Transfer money to another account
- View transaction history
- Change password

### 🧑‍💼 Employee
- Open a new customer account (Savings or Current)
- View all customers and search by account number
- Cash deposit / withdraw at the counter
- Close a customer account

### 👔 Manager
- Add and remove employees
- Update employee salary
- Run monthly update (profit for Savings, fee for Current)
- View bank report (total customers, total money, salary cost)
- Can also use all employee features

---

## 🧠 OOP Concepts Used

| Concept | Where it is used |
|---|---|
| **Abstraction** | `Person` and `Account` are abstract classes (pure virtual functions) |
| **Inheritance** | `Customer` and `Employee` inherit `Person`. `Manager` inherits `Employee`. `SavingsAccount` and `CurrentAccount` inherit `Account` |
| **Polymorphism** | `canWithdraw()`, `monthlyUpdate()`, `displayInfo()` and `getRole()` behave differently for each class (virtual functions) |
| **Composition** | `Customer` has an `Account`, `Account` has `Transaction`s, `Bank` has customers, employees and a manager |
| **Encapsulation** | Data members are `private` / `protected` and accessed through getters and setters |
| **Other** | Dynamic memory (`new` / `delete`), destructors, static members, file handling (`fstream`), input validation |

### Class Diagram

```
            Person (abstract)
           /                \
     Customer             Employee
        |                    |
        | has-a           Manager
        v
   Account (abstract) ---has-many---> Transaction
     /          \
Savings      Current
Account      Account

Bank  ---has---> Customers[], Employees[], Manager
```

---

## 📁 Project Structure

```
BankManagementSystem/
├── src/
│   ├── main.cpp             # program starts here
│   ├── Bank.cpp             # all menus + file handling
│   ├── Person.cpp           # abstract base class for users
│   ├── Customer.cpp         # Customer class
│   ├── Employee.cpp         # Employee class
│   ├── Manager.cpp          # Manager class
│   ├── Account.cpp          # abstract Account class
│   ├── SavingsAccount.cpp   # Savings account rules
│   ├── CurrentAccount.cpp   # Current account rules
│   ├── Transaction.cpp      # one history record
│   └── Utils.cpp            # safe input helper functions
├── .gitignore
├── LICENSE
└── README.md
```

Each class is in its own `.cpp` file. `main.cpp` includes `Bank.cpp`, and
`Bank.cpp` includes the other class files. Every file has an include guard,
so no file is added twice.

---

## ▶️ How to Run

> **Note:** Compile only `main.cpp`. It already includes all other files.

### Using g++ (Windows / Linux / Mac)
```bash
g++ src/main.cpp -o bank
./bank          # on Windows: bank.exe
```

### Using Dev-C++
Open `src/main.cpp` and press **F11** (Compile & Run).

### Using Visual Studio
Add only `main.cpp` to **Source Files** (keep other files in the same folder).
If you added all files, right-click each other `.cpp` file →
**Properties** → **Excluded From Build** = **Yes**.

---

## 🔑 Demo Logins

Demo data is created automatically the first time you run the program.

| Role | Username | Password | Account |
|---|---|---|---|
| Manager | `admin` | `admin123` | - |
| Employee | `sara` | `sara123` | - |
| Customer | `ali` | `ali123` | 1001 (Savings) |
| Customer | `fatima` | `fatima123` | 1002 (Current) |

Data is saved in `bankdata.txt`. Delete this file to start fresh.

---

## 📋 Account Rules

| Account Type | Rule |
|---|---|
| **Savings** | Must keep at least Rs. 1000. Gets 1% monthly profit |
| **Current** | Can go below zero up to Rs. 5000 (overdraft). Rs. 100 monthly fee |

---

## 🖥️ Sample Output

```
==================================================
          WELCOME TO FAST NATIONAL BANK
==================================================
1. Customer Login
2. Employee Login
3. Manager Login
0. Exit
Enter your choice: 1
Username: ali
Password: ali123

Login successful! Welcome, Ali Hassan.

---------- Customer Details ----------
Name           : Ali Hassan
CNIC           : 35202-3333333-3
Phone          : 0300-3333333
Username       : ali
Account Number : 1001
Account Type   : Savings
Balance        : Rs. 50000.00
```

---

## 🛠️ Technologies

- **Language:** C++ (C++11)
- **Concepts:** Object Oriented Programming, File Handling
- **Tools:** g++ / Dev-C++ / Visual Studio

---

## 📄 License

This project is licensed under the MIT License. See [LICENSE](LICENSE) for details.
