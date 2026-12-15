#include <iostream>
#include <fstream>
#include "Saraha.h"
using namespace std;

// the loading and saving functions of the Saraha class

const string USERS_FILE = "users.txt";
const string CONTACTS_FILE = "contacts.txt";
const string MESSAGES_FILE = "messages.txt";
const string FAVORITES_FILE = "favorites.txt";

// ---------------------- loading the files 

// if a file does not exist, its while loop does not run (start empty)

// each line: id|username|password
// the file is saved in order of ID, so push_back puts user x at index x - 1
// Time: O(n) | Space: O(n) -> n = number of users; one push_back per line
void Saraha::loadUsers()
{
    ifstream inFile(USERS_FILE);  // open users.txt for reading
    int id;
    char separator;               // a box for exactly ONE character (the '|')
    string username, password;

    while (inFile >> id >> separator)
    {
        getline(inFile, username, '|');
        getline(inFile, password);
        users.push_back(User(id, username, password));
    }
}

// each line: userID contactID
// Time: O(n^2) worst | Space: O(n) -> n = contacts in the file; each addContact may shift the contacts
void Saraha::loadContacts()
{
    ifstream inFile(CONTACTS_FILE);
    int userID, contactID;

    while (inFile >> userID >> contactID)  // read 2 numbers per round
    //Since it's only numbers, >> is enough. It skips the space between them and the newline after them automaticall
    {
        if (userExists(userID) && userExists(contactID))
        {
            getUser(userID).addContact(contactID);
        }
    }
}

// each line: messageID|senderID|receiverID|text
// the file is ordered from oldest to newest, so pushing in the same order
// puts the latest message on the top of the stack again
// Time: O(n) | Space: O(n) -> n = number of messages; each line: 1 push + 1 push_back, both O(1)
void Saraha::loadMessages()
{
    ifstream inFile(MESSAGES_FILE);
    Message m;
    char separator;

    while (inFile >> m.messageID >> separator >> m.senderID >> separator
                  >> m.receiverID >> separator)
    {
        getline(inFile, m.text);     // the rest of the line = the text

        if (userExists(m.senderID) && userExists(m.receiverID))
        {
            getUser(m.senderID).addSent(m);       // push on sender's stacks
            getUser(m.receiverID).addReceived(m);     // add to receiver's vector
        }

        if (m.messageID >= nextMessageID)
        {
            nextMessageID = m.messageID + 1;
        }
    }
}

// each line: userID messageID (from oldest to newest favorite of each user)
// Time: O(n^2) worst | Space: O(n) -> n = number of messages; each favorite searches the received vector
void Saraha::loadFavorites()
{
    ifstream inFile(FAVORITES_FILE);
    int userID, messageID;

    while (inFile >> userID >> messageID)
    {
        if (userExists(userID))
        {
            getUser(userID).addFavorite(messageID);
        }
    }
}

// --------------------------- saving the files 

// prints an error if the file could not be opened for writing
// Time: O(1) | Space: O(1)
void checkFile(const ofstream &outFile, const string &fileName)
{
    if (!outFile)   // the stream is in the fail state = the file couldn't be opened
    {
        cout << "Error: could not save " << fileName << endl;
    }
}

// insertion sort: orders the messages by ID (from oldest to newest)
// Time: O(n^2) worst, O(n) if almost sorted | Space: O(1) -> n = size of the vector; insertion sort, in place
void sortByID(vector<Message> &messages)
{
    int n = messages.size();

    for (int i = 1; i < n; i++)
    {
        Message key = messages[i];
        int j = i - 1;

        // move the messages with a larger ID one position to the right
        while (j >= 0 && messages[j].messageID > key.messageID)
        {
            messages[j + 1] = messages[j];
            j--;
        }
        messages[j + 1] = key;
    }
}

// Time: O(n) | Space: O(1) -> n = number of users; one line per user
void Saraha::saveUsers() const
{
    ofstream outFile(USERS_FILE);        // opens AND ERASES users.txt
    checkFile(outFile, USERS_FILE);
    int n = users.size();

    for (int i = 0; i < n; i++)
    {
        outFile << users[i].getID() << "|" << users[i].getUsername() << "|"
                << users[i].getPassword() << endl;
    }
}

// Time: O(n) | Space: O(1) -> n = all contacts of all users; one line each, the list is a reference (no copy)
void Saraha::saveContacts() const
{
    ofstream outFile(CONTACTS_FILE);
    checkFile(outFile, CONTACTS_FILE);
    int n = users.size();

    for (int i = 0; i < n; i++)
    {
        const vector<int> &contacts = users[i].getContacts();
        int c = contacts.size();

        for (int j = 0; j < c; j++)
        {
            outFile << users[i].getID() << " " << contacts[j] << endl;
        }
    }
}

// every message is in the sent stack of exactly one user:
// collect them all, sort them by ID with insertion sort, then write them
// Time: O(n^2) worst | Space: O(n) -> n = all messages; collect O(n) + insertion sort O(n^2) + write O(n)
void Saraha::saveMessages() const
{
    vector<Message> allMessages;
    int n = users.size();

    for (int i = 0; i < n; i++)
    {
        vector<Message> sent = users[i].getSentList();  // each user's stack as a list
        int s = sent.size();

        for (int j = 0; j < s; j++)
        {
            allMessages.push_back(sent[j]);
        }
    }

    sortByID(allMessages);   // 2) SORT

    ofstream outFile(MESSAGES_FILE);
    checkFile(outFile, MESSAGES_FILE);
    int total = allMessages.size();

    for (int i = 0; i < total; i++)
    {
        outFile << allMessages[i].messageID << "|" << allMessages[i].senderID << "|"
                << allMessages[i].receiverID << "|" << allMessages[i].text << endl;
    }
}

// the list is from the oldest favorite to the newest,
// so the same order is pushed again when loading
// Time: O(n) | Space: O(n) -> n = all favorites; one line each, copies one user's queue at a time
void Saraha::saveFavorites() const
{
    ofstream outFile(FAVORITES_FILE);
    checkFile(outFile, FAVORITES_FILE);
    int n = users.size();

    for (int i = 0; i < n; i++)
    {
        vector<Message> favorites = users[i].getFavoritesList();
        int f = favorites.size();

        for (int j = 0; j < f; j++)
        {
            outFile << users[i].getID() << " " << favorites[j].messageID << endl;
        }
    }
}
