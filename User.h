#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <stack>
#include <queue>
#include "Message.h" //we need the message struct
using namespace std;


class User
{
public:
    //This is the constructor. It has the same name as the class and no return type. It runs automatically when a User is created
    User(int theID, const string &theUsername, const string &thePassword);

    //get... return a private value so others can read it
    int getID() const;
    string getUsername() const;
    string getPassword() const;
    bool checkPassword(const string &enteredPassword) const;
    void setPassword(const string &newPassword); //change private value

    // contacts
    int searchContact(int contactID) const; //return contanct as index or -1
    void addContact(int contactID);
    void removeContact(int contactID);
    const vector<int> &getContacts() const; //give the list of actual contacts to read but readonly

    // sent messages
    void addSent(const Message &m); //add message sent to the top of the stack
    bool hasSentMessages() const; //is the stack not empty
    Message undoLastSent();
    vector<Message> getSentList() const; //get a copy of the stack as a list to print

    // received messages
    void addReceived(const Message &m); //add messages received to the vectorrr in order of arrival
    int searchReceived(int messageID) const; //with contact id
    void removeReceived(int messageID);
    int countReceived() const;
    vector<Message> getReceivedFrom(int senderID) const; //filter by sender

    // favorite messages
    bool isFavorite(int messageID) const;
    void addFavorite(int messageID);
    bool hasFavorites() const;
    Message removeOldestFavorite(); //take off the front of the queue
    void removeFavorite(int messageID); //remove one specific message
    vector<Message> getFavoritesList() const;

private:
    int id;
    string username;
    string password;
    vector<int> contacts;       // IDs of the contacts, always sorted (ascending)
    // here we used sorted vector , so it can be searched with binary search which is fast

    stack<Message> sent;        // the last sent message is on the top
    // used stack to undo and remove last sent message and the top is always the newest

    vector<Message> received;   // in order of arrival
    //used vector as messages are kept in arrival order, and we need to go over and filter them

    queue<Message> favorites;   // the oldest favorite is at the front
    //used queue , as remove the oldest fav, and the front of the queue is always the oldest
};

#endif
