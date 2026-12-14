#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <stack>
#include <queue>
#include "Message.h"
using namespace std;

class User
{
public:
    User(int theID, const string &theUsername, const string &thePassword);

    int getID() const;
    string getUsername() const;
    string getPassword() const;
    bool checkPassword(const string &enteredPassword) const;
    void setPassword(const string &newPassword);

    // contacts
    int searchContact(int contactID) const;
    void addContact(int contactID);
    void removeContact(int contactID);
    const vector<int> &getContacts() const;

    // sent messages
    void addSent(const Message &m);
    bool hasSentMessages() const;
    Message undoLastSent();
    stack<Message> getSent() const;
    void viewSent() const;

    // received messages
    void addReceived(const Message &m);
    int searchReceived(int messageID) const;
    void removeReceived(int messageID);
    bool hasReceivedMessages() const;
    int countReceived() const;
    void viewAllReceived() const;
    void viewReceivedFrom(int senderID) const;

    // favorite messages
    bool isFavorite(int messageID) const;
    void addFavorite(int messageID);
    bool hasFavorites() const;
    Message removeOldestFavorite();
    void removeFavorite(int messageID);
    queue<Message> getFavorites() const;
    void viewFavorites() const;

private:
    int id;
    string username;
    string password;
    vector<int> contacts;       // IDs of the contacts, always sorted (ascending)
    stack<Message> sent;        // the last sent message is on the top
    vector<Message> received;   // in order of arrival
    queue<Message> favorites;   // the oldest favorite is at the front
};

#endif
