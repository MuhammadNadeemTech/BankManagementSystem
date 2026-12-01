// Utils.cpp
// Small helper functions for safe input (so the program does not crash on wrong input).

// Include guard: makes sure this file is added only ONE time,
// even if many other files include it.
#ifndef UTILS_CPP
#define UTILS_CPP

#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

static void checkEndOfInput()
{
    if (cin.eof())
    {
        cout << "\nInput ended. Exiting program.\n";
        exit(0);
    }
}

int readInt(string prompt, int min, int max)
{
    int value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= min && value <= max)
        {
            cin.ignore(1000, '\n');
            return value;
        }
        checkEndOfInput();
        cout << "Invalid input! Please enter a number from " << min << " to " << max << ".\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

double readAmount(string prompt)
{
    double value;
    while (true)
    {
        cout << prompt;
        if (cin >> value && value > 0)
        {
            cin.ignore(1000, '\n');
            return value;
        }
        checkEndOfInput();
        cout << "Invalid amount! Amount must be greater than 0.\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

string readText(string prompt)
{
    string text;
    while (true)
    {
        cout << prompt;
        getline(cin, text);
        checkEndOfInput();
        if (text.length() > 0)
            return text;
        cout << "This field can not be empty.\n";
    }
}

void printLine()
{
    cout << "==================================================\n";
}

void pressEnter()
{
    cout << "\nPress Enter to continue...";
    string temp;
    getline(cin, temp);
    checkEndOfInput();
}

#endif
