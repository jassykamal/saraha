#include <iostream>
#include "User.h"
using namespace std;

// prints a received message: only the ID of the sender is shown (anonymous)
void printReceived(const Message &m)
{
    cout << "Message #" << m.messageID << " from user ID " << m.senderID
         << ": " << m.text << endl;
}

User::User(int theID, const string &theUsername, const string &thePassword)
{
    id = theID;
    username = theUsername;
    password = thePassword;
}

int User::getID() const
{
    return id;
}

string User::getUsername() const
{
    return username;
}

string User::getPassword() const
{
    return password;
}

bool User::checkPassword(const string &enteredPassword) const
{
    return password == enteredPassword;
}

void User::setPassword(const string &newPassword)
{
    password = newPassword;
}

// ==================== contacts (sorted vector) ====================

// iterative binary search: returns the index of contactID, or -1 if not found
int User::searchContact(int contactID) const
{
    int low = 0;
    int high = contacts.size() - 1;

    while (low <= high)
    {
        int mid = low + (high - low) / 2;

        if (contacts[mid] == contactID)
        {
            return mid;              // contact found
        }
        else if (contacts[mid] < contactID)
        {
            low = mid + 1;           // contact is in the right half
        }
        else
        {
            high = mid - 1;          // contact is in the left half
        }
    }
    return -1;                       // contact not found
}

// puts the new contact in its correct place (one step of insertion sort),
// so the vector stays sorted for the binary search
void User::addContact(int contactID)
{
    contacts.push_back(contactID);   // make a place at the end
    int j = contacts.size() - 2;     // last one of the old contacts

    // move the larger IDs one position to the right
    while (j >= 0 && contacts[j] > contactID)
    {
        contacts[j + 1] = contacts[j];
        j--;
    }
    contacts[j + 1] = contactID;
}

// finds the contact with binary search, then erases it
// (erase shifts the next ones to the left, so the vector stays sorted)
void User::removeContact(int contactID)
{
    int index = searchContact(contactID);

    if (index != -1)
    {
        contacts.erase(contacts.begin() + index);
    }
}

const vector<int> &User::getContacts() const
{
    return contacts;
}

// ==================== sent messages (stack) ====================

void User::addSent(const Message &m)
{
    sent.push(m);
}

bool User::hasSentMessages() const
{
    return !sent.empty();
}

// removes the last sent message and returns it
// (check hasSentMessages() before calling it)
Message User::undoLastSent()
{
    Message last = sent.top();
    sent.pop();
    return last;
}

// returns a copy of the stack, so the real one is not changed
stack<Message> User::getSent() const
{
    return sent;
}

// prints the sent messages from latest to oldest
void User::viewSent() const
{
    if (sent.empty())
    {
        cout << "No sent messages." << endl;
        return;
    }

    stack<Message> temp(sent);       // pop the copy, not the real stack
    while (!temp.empty())
    {
        Message m = temp.top();
        cout << "Message #" << m.messageID << " to user ID " << m.receiverID
             << ": " << m.text << endl;
        temp.pop();
    }
}

// ==================== received messages (vector) ====================

void User::addReceived(const Message &m)
{
    received.push_back(m);
}

// sequential search: returns the index of the message, or -1 if not found
int User::searchReceived(int messageID) const
{
    int n = received.size();

    for (int i = 0; i < n; i++)
    {
        if (received[i].messageID == messageID)
        {
            return i;
        }
    }
    return -1;
}

// used when the sender undoes a message
void User::removeReceived(int messageID)
{
    int index = searchReceived(messageID);

    if (index != -1)
    {
        received.erase(received.begin() + index);
    }
}

bool User::hasReceivedMessages() const
{
    return !received.empty();
}

int User::countReceived() const
{
    return received.size();
}

void User::viewAllReceived() const
{
    int n = received.size();

    for (int i = 0; i < n; i++)
    {
        printReceived(received[i]);
    }
}

// sequential search that does not stop at the first match:
// prints every message that came from senderID
void User::viewReceivedFrom(int senderID) const
{
    int n = received.size();
    bool found = false;

    for (int i = 0; i < n; i++)
    {
        if (received[i].senderID == senderID)
        {
            printReceived(received[i]);
            found = true;
        }
    }

    if (!found)
    {
        cout << "No messages from user ID " << senderID << "." << endl;
    }
}

// ==================== favorite messages (queue) ====================

bool User::isFavorite(int messageID) const
{
    queue<Message> temp(favorites);

    while (!temp.empty())
    {
        if (temp.front().messageID == messageID)
        {
            return true;
        }
        temp.pop();
    }
    return false;
}

// adds one of the received messages to the rear of the queue
void User::addFavorite(int messageID)
{
    int index = searchReceived(messageID);

    if (index != -1)
    {
        favorites.push(received[index]);
    }
}

bool User::hasFavorites() const
{
    return !favorites.empty();
}

// removes the oldest favorite (the front) and returns it
// (check hasFavorites() before calling it)
Message User::removeOldestFavorite()
{
    Message oldest = favorites.front();
    favorites.pop();
    return oldest;
}

// used when the sender undoes a message that is in the favorites:
// each message is taken from the front and pushed again at the rear,
// except the removed one, so the others keep their order
void User::removeFavorite(int messageID)
{
    int n = favorites.size();

    for (int i = 0; i < n; i++)
    {
        Message m = favorites.front();
        favorites.pop();

        if (m.messageID != messageID)
        {
            favorites.push(m);
        }
    }
}

// returns a copy of the queue, so the real one is not changed
queue<Message> User::getFavorites() const
{
    return favorites;
}

// prints the favorites from oldest to newest
void User::viewFavorites() const
{
    if (favorites.empty())
    {
        cout << "Favorites is empty." << endl;
        return;
    }

    queue<Message> temp(favorites);  // pop the copy, not the real queue
    while (!temp.empty())
    {
        printReceived(temp.front());
        temp.pop();
    }
}
