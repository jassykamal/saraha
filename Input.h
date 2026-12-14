#ifndef INPUT_H
#define INPUT_H

#include <string>
using namespace std;

// helpers for reading from the keyboard safely
bool isBlank(const string &s);
string readLine(const string &prompt);
int readInt(const string &prompt);

#endif
