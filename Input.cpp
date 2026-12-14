#include <iostream>
#include <cstdlib>
#include <cctype>
#include "Input.h"
using namespace std;

// returns true if the string is empty or has only spaces
bool isBlank(const string &s)
{
    int n = s.size();

    for (int i = 0; i < n; i++)
    {
        if (!isspace((unsigned char)s[i]))
        {
            return false;
        }
    }
    return true;
}

// the input was closed (Ctrl+Z): stop, everything is already saved
void stopIfInputEnded()
{
    if (cin.eof())
    {
        cout << endl << "Input ended. Goodbye!" << endl;
        exit(0);
    }
}

// reads a whole line (the text can contain spaces)
string readLine(const string &prompt)
{
    string line;
    cout << prompt;

    if (!getline(cin, line))
    {
        stopIfInputEnded();
    }
    return line;
}

// reads an int, and asks again until the user enters a valid number
int readInt(const string &prompt)
{
    int value;
    string rest;

    while (true)
    {
        cout << prompt;

        if (cin >> value)
        {
            getline(cin, rest);      // remove the rest of the line
            if (isBlank(rest))       // "12abc" is not a valid number
            {
                return value;
            }
        }
        else
        {
            stopIfInputEnded();
            cin.clear();             // fix cin after the bad input
            getline(cin, rest);      // throw the bad input away
        }
        cout << "Invalid input, please enter a number." << endl;
    }
}
