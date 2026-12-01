// Person.cpp
// Abstract base class for every user of the bank (Customer, Employee, Manager).
// It has pure virtual functions, so we can NOT make an object of Person directly.

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef PERSON_CPP
#define PERSON_CPP

#include <string>
using namespace std;

// Abstract base class for every user of the bank (Customer, Employee, Manager).
// It has pure virtual functions, so we can NOT make an object of Person directly.

class Person
{
protected:
    string name;
    string cnic;
    string phone;
    string username;
    string password;

public:
    Person();
    Person(string name, string cnic, string phone, string username, string password);
    virtual ~Person();

    bool login(string user, string pass) const;
    bool changePassword(string oldPass, string newPass);

    // getters
    string getName() const;
    string getCnic() const;
    string getPhone() const;
    string getUsername() const;
    string getPassword() const;

    // setters
    void setPhone(string newPhone);

    // pure virtual functions (abstraction + polymorphism)
    virtual void displayInfo() const = 0;
    virtual string getRole() const = 0;
};

// ---------------- Function definitions ----------------

Person::Person()
{
    name = "";
    cnic = "";
    phone = "";
    username = "";
    password = "";
}

Person::Person(string name, string cnic, string phone, string username, string password)
{
    this->name = name;
    this->cnic = cnic;
    this->phone = phone;
    this->username = username;
    this->password = password;
}

Person::~Person()
{
}

bool Person::login(string user, string pass) const
{
    return (username == user && password == pass);
}

bool Person::changePassword(string oldPass, string newPass)
{
    if (oldPass != password)
        return false;
    if (newPass.length() < 4)
        return false;
    password = newPass;
    return true;
}

string Person::getName() const { return name; }
string Person::getCnic() const { return cnic; }
string Person::getPhone() const { return phone; }
string Person::getUsername() const { return username; }
string Person::getPassword() const { return password; }

void Person::setPhone(string newPhone)
{
    phone = newPhone;
}

#endif
