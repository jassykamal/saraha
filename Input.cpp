#include <iostream> // for cin, cout, getline,, used by readline/readint
#include <cstdlib> //exit()
#include <cctype> //isspace()
#include "Input.h" // the compiler check that the declarations and the code match
using namespace std;

// returns true if the string is empty or has only spaces
// Time: O(n) | Space: O(1) -> n = length of the string; checks each character once
bool isBlank(const string &s)
{
    int n = s.size();

    for (int i = 0; i < n; i++)
    {
        if (!isspace((unsigned char)s[i])) // unsigned char is a small safety case, isspace can crash on special chaaracters, such as arabic letters, if they're passed as normal char. so cast prevent that
        {
            return false;
        }
    }
    return true; // found only spaces or nothing : "" "  " or "\t" "\n"
}

// the input was closed (Ctrl+Z): stop, everything is already saved
//This function checks if there is no more input left to read; if the input has ended, it prints a goodbye message and immediately closes the entire program.

// Time: O(1) | Space: O(1) -> one check, no loop
void stopIfInputEnded() 
{
    if (cin.eof()) // did the input end?-- do eof() means end of file,, its true when there is no more input at all (file ran out of text) or ctr+z
    {
        cout << endl << "Input ended. Goodbye!" << endl;
        exit(0); // stop the whole program, 0 meand ended normally
    }
} 
//its needed as after the input ends every read fails forever, without this check , readint would print invalid input in an endless loop

// reads a whole line (the text can contain spaces)
// Time: O(n) | Space: O(n) -> n = length of the typed line; reads it and stores it
string readLine(const string &prompt)
{
    string line;
    cout << prompt; //show the question

    if (!getline(cin, line)) // read the whole line, if it failed
    {
        stopIfInputEnded(); //quit as the input ended
    }
    return line;
}

// reads an int, and asks again until the user enters a valid number
// Time: O(n) per try | Space: O(n) -> n = length of the typed line; repeats until the input is valid
int readInt(const string &prompt)
{
    int value;
    string rest;

    while (true)
    {
        cout << prompt;

        if (cin >> value)
        {
            getline(cin, rest);      // remove the rest of the line as take everything left of the line , incl \n
            if (isBlank(rest))       // nothing after the number excpet spaces? then its valid ,,"12abc" is not a valid number
            {
                return value; //valid, 
            }
        }
        else
        {
            stopIfInputEnded(); //was it Ctrl Z -> quit
            cin.clear();             // if the input was broken as int instead of string...etc cin.clear() does not erase text it resets an internal "error switch" inside cin. so we can use cin or getline again
            getline(cin, rest);      // throw the bad input away
        }
        cout << "Invalid input, please enter a number." << endl;
    }
}
