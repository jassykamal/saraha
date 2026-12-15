#ifndef INPUT_H
#define INPUT_H

#include <string>
using namespace std;

//These are declarations,, each one is only the function's first line,withe not body
// helpers for reading from the keyboard safely
bool isBlank(const string &s);
string readLine(const string &prompt);
int readInt(const string &prompt);

#endif
