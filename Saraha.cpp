#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cctype>
#include "Saraha.h"
using namespace std;

const string USERS_FILE = "users.txt";
const string CONTACTS_FILE = "contacts.txt";
const string MESSAGES_FILE = "messages.txt";
const string FAVORITES_FILE = "favorites.txt";

// ==================== reading input ====================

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

// ==================== main menu ====================

Saraha::Saraha()
{
    nextUserID = 1;
    nextMessageID = 1;
}

void Saraha::run()
{
    loadData();

    while (true)
    {
        cout << endl << "===== Modified Saraha =====" << endl;
        cout << "1) Register" << endl;
        cout << "2) Login" << endl;
        cout << "3) Exit" << endl;
        int choice = readInt("Enter your choice: ");

        if (choice == 1)
        {
            registerUser();
        }
        else if (choice == 2)
        {
            login();
        }
        else if (choice == 3)
        {
            cout << "Goodbye!" << endl;
            break;
        }
        else
        {
            cout << "Invalid choice." << endl;
        }
    }
}

// searching the map (balanced binary search tree) is O(log n)
bool Saraha::userExists(int id) const
{
    return users.find(id) != users.end();
}

// the map is ordered by ID, not by username, so this is a sequential search
bool Saraha::usernameExists(const string &username) const
{
    map<int, User>::const_iterator it;

    for (it = users.begin(); it != users.end(); it++)
    {
        if (it->second.getUsername() == username)
        {
            return true;
        }
    }
    return false;
}

void Saraha::registerUser()
{
    string username = readLine("Username: ");

    if (isBlank(username))
    {
        cout << "The username can't be empty." << endl;
        return;
    }
    if (username.find('|') != string::npos)
    {
        cout << "The username can't contain '|'." << endl;   // separator in the file
        return;
    }
    if (usernameExists(username))
    {
        cout << "This username is already taken." << endl;
        return;
    }

    string password = readLine("Password: ");

    if (isBlank(password))
    {
        cout << "The password can't be empty." << endl;
        return;
    }

    int id = nextUserID;
    nextUserID++;
    users[id] = User(id, username, password);
    saveUsers();

    cout << "Registered successfully. Your ID is " << id
         << " (use it to login)." << endl;
}

void Saraha::login()
{
    int id = readInt("ID: ");

    if (!userExists(id))
    {
        cout << "There is no user with this ID." << endl;
        return;
    }

    string password = readLine("Password: ");

    if (!users[id].checkPassword(password))
    {
        cout << "Wrong password." << endl;
        return;
    }

    cout << "Welcome " << users[id].getUsername() << "!" << endl;
    userMenu(users[id]);
}

// ==================== user menu ====================

void Saraha::userMenu(User &user)
{
    while (true)
    {
        cout << endl << "===== " << user.getUsername()
             << " (ID " << user.getID() << ") =====" << endl;
        cout << " 1) Add a contact" << endl;
        cout << " 2) Send a message" << endl;
        cout << " 3) Undo the last sent message" << endl;
        cout << " 4) Search for a contact" << endl;
        cout << " 5) View the contacts of a user" << endl;
        cout << " 6) View sent messages (latest to oldest)" << endl;
        cout << " 7) View received messages from a contact" << endl;
        cout << " 8) Put a message in favorites" << endl;
        cout << " 9) Remove the oldest message from favorites" << endl;
        cout << "10) View favorite messages" << endl;
        cout << "11) Logout" << endl;
        int choice = readInt("Enter your choice: ");
        cout << endl;

        if (choice == 1)
        {
            addContact(user);
        }
        else if (choice == 2)
        {
            sendMessage(user);
        }
        else if (choice == 3)
        {
            undoMessage(user);
        }
        else if (choice == 4)
        {
            searchContact(user);
        }
        else if (choice == 5)
        {
            viewContacts(user);
        }
        else if (choice == 6)
        {
            user.viewSent();
        }
        else if (choice == 7)
        {
            viewReceived(user);
        }
        else if (choice == 8)
        {
            addToFavorites(user);
        }
        else if (choice == 9)
        {
            removeFromFavorites(user);
        }
        else if (choice == 10)
        {
            user.viewFavorites();
        }
        else if (choice == 11)
        {
            cout << "Logged out." << endl;
            break;
        }
        else
        {
            cout << "Invalid choice." << endl;
        }
    }
}

void Saraha::addContact(User &user)
{
    int contactID = readInt("ID of the user to add: ");

    if (contactID == user.getID())
    {
        cout << "You can't add yourself." << endl;
    }
    else if (!userExists(contactID))
    {
        cout << "There is no user with this ID." << endl;
    }
    else if (user.searchContact(contactID) != -1)
    {
        cout << "This user is already in your contacts." << endl;
    }
    else
    {
        user.addContact(contactID);
        saveContacts();
        cout << "User ID " << contactID << " added to your contacts." << endl;
    }
}

void Saraha::sendMessage(User &user)
{
    int receiverID = readInt("ID of the receiver: ");

    if (user.searchContact(receiverID) == -1)
    {
        cout << "You can only send to your contacts." << endl;
        return;
    }

    string text = readLine("Message: ");

    if (isBlank(text))
    {
        cout << "The message can't be empty." << endl;
        return;
    }

    Message m;
    m.messageID = nextMessageID;
    m.senderID = user.getID();
    m.receiverID = receiverID;
    m.text = text;
    nextMessageID++;

    // the sender and the receiver each have a copy of the message
    user.addSent(m);
    users[receiverID].addReceived(m);
    saveMessages();

    cout << "Message #" << m.messageID << " sent." << endl;
}

void Saraha::undoMessage(User &user)
{
    if (!user.hasSentMessages())
    {
        cout << "No messages to undo." << endl;
        return;
    }

    // remove it from the sender, then from the receiver
    Message m = user.undoLastSent();
    users[m.receiverID].removeReceived(m.messageID);
    users[m.receiverID].removeFavorite(m.messageID);
    saveMessages();
    saveFavorites();

    cout << "Message #" << m.messageID << " to user ID " << m.receiverID
         << " was undone: " << m.text << endl;
}

void Saraha::searchContact(const User &user)
{
    int contactID = readInt("ID of the contact: ");

    if (user.searchContact(contactID) == -1)
    {
        cout << "NOT FOUND" << endl;
    }
    else
    {
        // only the ID is shown, so the senders stay anonymous
        cout << "Found: user ID " << contactID << " is in your contacts." << endl;
    }
}

void Saraha::viewContacts(const User &user)
{
    cout << "(Enter your own ID, " << user.getID()
         << ", to view your contacts)" << endl;
    int id = readInt("User ID: ");

    if (!userExists(id))
    {
        cout << "There is no user with this ID." << endl;
        return;
    }

    const vector<int> &contacts = users[id].getContacts();
    int n = contacts.size();

    if (n == 0)
    {
        cout << "User ID " << id << " has no contacts." << endl;
        return;
    }

    cout << "Contacts of user ID " << id << ":" << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "User ID " << contacts[i] << endl;   // no username (anonymous)
    }
}

void Saraha::viewReceived(const User &user)
{
    if (!user.hasReceivedMessages())
    {
        cout << "No received messages." << endl;
        return;
    }

    int senderID = readInt("ID of the sender (0 = all senders): ");

    if (senderID == 0)
    {
        user.viewAllReceived();
    }
    else
    {
        user.viewReceivedFrom(senderID);
    }
}

void Saraha::addToFavorites(User &user)
{
    if (!user.hasReceivedMessages())
    {
        cout << "No received messages." << endl;
        return;
    }

    // show the messages, so the user knows their IDs
    user.viewAllReceived();
    int messageID = readInt("ID of the message to put in favorites: ");

    if (user.searchReceived(messageID) == -1)
    {
        cout << "You have no received message with this ID." << endl;
    }
    else if (user.isFavorite(messageID))
    {
        cout << "This message is already in favorites." << endl;
    }
    else
    {
        user.addFavorite(messageID);
        saveFavorites();
        cout << "Message #" << messageID << " added to favorites." << endl;
    }
}

void Saraha::removeFromFavorites(User &user)
{
    if (!user.hasFavorites())
    {
        cout << "Favorites is empty." << endl;
        return;
    }

    Message m = user.removeOldestFavorite();
    saveFavorites();
    cout << "Message #" << m.messageID << " removed from favorites: "
         << m.text << endl;
}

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
        users[id] = User(id, username, password);

        // the next new ID must be larger than all the used IDs
        if (id >= nextUserID)
        {
            nextUserID = id + 1;
        }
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
            users[userID].addContact(contactID);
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
            users[m.senderID].addSent(m);
            users[m.receiverID].addReceived(m);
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
            users[userID].addFavorite(messageID);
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

void Saraha::saveUsers() const
{
    ofstream outFile(USERS_FILE);
    checkFile(outFile, USERS_FILE);
    map<int, User>::const_iterator it;

    for (it = users.begin(); it != users.end(); it++)
    {
        outFile << it->first << "|" << it->second.getUsername() << "|"
                << it->second.getPassword() << endl;
    }
}

void Saraha::saveContacts() const
{
    ofstream outFile(CONTACTS_FILE);
    checkFile(outFile, CONTACTS_FILE);
    map<int, User>::const_iterator it;

    for (it = users.begin(); it != users.end(); it++)
    {
        const vector<int> &contacts = it->second.getContacts();
        int n = contacts.size();

        for (int i = 0; i < n; i++)
        {
            outFile << it->first << " " << contacts[i] << endl;
        }
    }
}

// message IDs increase with time, so a map with the message ID as a key
// puts the messages of all users in order from oldest to newest
void Saraha::saveMessages() const
{
    map<int, Message> allMessages;
    map<int, User>::const_iterator it;

    // every message is in the sent stack of exactly one user
    for (it = users.begin(); it != users.end(); it++)
    {
        stack<Message> temp = it->second.getSent();
        while (!temp.empty())
        {
            allMessages[temp.top().messageID] = temp.top();
            temp.pop();
        }
    }

    ofstream outFile(MESSAGES_FILE);
    checkFile(outFile, MESSAGES_FILE);
    map<int, Message>::const_iterator itr;

    for (itr = allMessages.begin(); itr != allMessages.end(); itr++)
    {
        outFile << itr->second.messageID << "|" << itr->second.senderID << "|"
                << itr->second.receiverID << "|" << itr->second.text << endl;
    }
}

// popping the copy of the queue gives the oldest favorite first,
// so the same order is pushed again when loading
void Saraha::saveFavorites() const
{
    ofstream outFile(FAVORITES_FILE);
    checkFile(outFile, FAVORITES_FILE);
    map<int, User>::const_iterator it;

    for (it = users.begin(); it != users.end(); it++)
    {
        queue<Message> temp = it->second.getFavorites();
        while (!temp.empty())
        {
            outFile << it->first << " " << temp.front().messageID << endl;
            temp.pop();
        }
    }
}
