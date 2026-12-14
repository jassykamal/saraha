#include <iostream>
#include <fstream>
#include "Saraha.h"
using namespace std;

// the loading and saving functions of the Saraha class

const string USERS_FILE = "users.txt";
const string CONTACTS_FILE = "contacts.txt";
const string MESSAGES_FILE = "messages.txt";
const string FAVORITES_FILE = "favorites.txt";

// ==================== loading the files ====================

// if a file does not exist, its while loop does not run (start empty)
// the order is important: the messages need the users,
// and the favorites need the messages
void Saraha::loadData()
{
    loadUsers();
    loadContacts();
    loadMessages();
    loadFavorites();
}

// each line: id|username|password
// the file is saved in order of ID, so push_back puts user x at index x - 1
void Saraha::loadUsers()
{
    ifstream inFile(USERS_FILE);
    int id;
    char separator;
    string username, password;

    while (inFile >> id >> separator)
    {
        getline(inFile, username, '|');
        getline(inFile, password);
        users.push_back(User(id, username, password));
    }
}

// each line: userID contactID
void Saraha::loadContacts()
{
    ifstream inFile(CONTACTS_FILE);
    int userID, contactID;

    while (inFile >> userID >> contactID)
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
void Saraha::loadMessages()
{
    ifstream inFile(MESSAGES_FILE);
    Message m;
    char separator;

    while (inFile >> m.messageID >> separator >> m.senderID >> separator
                  >> m.receiverID >> separator)
    {
        getline(inFile, m.text);

        if (userExists(m.senderID) && userExists(m.receiverID))
        {
            getUser(m.senderID).addSent(m);
            getUser(m.receiverID).addReceived(m);
        }

        if (m.messageID >= nextMessageID)
        {
            nextMessageID = m.messageID + 1;
        }
    }
}

// each line: userID messageID (from oldest to newest favorite of each user)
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

// ==================== saving the files ====================

// prints an error if the file could not be opened for writing
void checkFile(const ofstream &outFile, const string &fileName)
{
    if (!outFile)
    {
        cout << "Error: could not save " << fileName << endl;
    }
}

// insertion sort: orders the messages by ID (from oldest to newest)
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

void Saraha::saveUsers() const
{
    ofstream outFile(USERS_FILE);
    checkFile(outFile, USERS_FILE);
    int n = users.size();

    for (int i = 0; i < n; i++)
    {
        outFile << users[i].getID() << "|" << users[i].getUsername() << "|"
                << users[i].getPassword() << endl;
    }
}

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
void Saraha::saveMessages() const
{
    vector<Message> allMessages;
    int n = users.size();

    for (int i = 0; i < n; i++)
    {
        stack<Message> temp = users[i].getSent();
        while (!temp.empty())
        {
            allMessages.push_back(temp.top());
            temp.pop();
        }
    }

    sortByID(allMessages);

    ofstream outFile(MESSAGES_FILE);
    checkFile(outFile, MESSAGES_FILE);
    int total = allMessages.size();

    for (int i = 0; i < total; i++)
    {
        outFile << allMessages[i].messageID << "|" << allMessages[i].senderID << "|"
                << allMessages[i].receiverID << "|" << allMessages[i].text << endl;
    }
}

// popping the copy of the queue gives the oldest favorite first,
// so the same order is pushed again when loading
void Saraha::saveFavorites() const
{
    ofstream outFile(FAVORITES_FILE);
    checkFile(outFile, FAVORITES_FILE);
    int n = users.size();

    for (int i = 0; i < n; i++)
    {
        queue<Message> temp = users[i].getFavorites();
        while (!temp.empty())
        {
            outFile << users[i].getID() << " " << temp.front().messageID << endl;
            temp.pop();
        }
    }
}
