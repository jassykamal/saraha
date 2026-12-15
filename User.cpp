#include "User.h"
using namespace std;

//User::getId() is the scope opperator, it means this getID is the one that belongs to the user class 
//inside these funcitons we can use id, pass, contacts and so on directly , they refer to the private data of the user the function was called on

// Time: O(1) | Space: O(1) -> just stores 3 values
User::User(int theID, const string &theUsername, const string &thePassword)
{
    id = theID; //copy the given values into the private data
    username = theUsername;
    password = thePassword;
}

// Time: O(1) | Space: O(1)
int User::getID() const
{
    return id;
}

// Time: O(1) | Space: O(1)
string User::getUsername() const
{
    return username;
}

// Time: O(1) | Space: O(1)
string User::getPassword() const //this exist only as sarahaFiles.cpp can write the password into users.txt
{
    return password;
}

// Time: O(1) | Space: O(1) -> one comparison
bool User::checkPassword(const string &enteredPassword) const
{
    return password == enteredPassword;
}

// Time: O(1) | Space: O(1)
void User::setPassword(const string &newPassword)
{
    password = newPassword;
}

// ------------------ contacts (sorted vector) 

// iterative binary search: returns the index of contactID, or -1 if not found
// Time: O(log n) | Space: O(1) -> n = number of contacts; binary search halves the range each step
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
// Time: O(n) | Space: O(1) -> n = number of contacts; may shift all the larger IDs one step right
void User::addContact(int contactID)
{
    contacts.push_back(contactID);   // make a place at the end
    int j = contacts.size() - 2;     // last one of the old contacts

    // move the larger IDs one position to the right
    while (j >= 0 && contacts[j] > contactID) //while the one on the left is bigger
    {
        contacts[j + 1] = contacts[j];
        j--;
    }
    contacts[j + 1] = contactID;
}

// finds the contact with binary search, then erases it
// Time: O(n) | Space: O(1) -> n = number of contacts; binary search O(log n), then erase shifts the rest left O(n)
void User::removeContact(int contactID)
{
    int index = searchContact(contactID);

    if (index != -1)
    {
        contacts.erase(contacts.begin() + index);
    }
}

//it gives the contacts list
// Time: O(1) | Space: O(1) -> returns a reference, no copy
const vector<int> &User::getContacts() const
{
    return contacts;
}

// --------------------- sent messages (stack) 

// Time: O(1) | Space: O(1) -> push on the top of the stack
void User::addSent(const Message &m)
{
    sent.push(m); //put on top
}

// Time: O(1) | Space: O(1)
bool User::hasSentMessages() const
{
    return !sent.empty();
}

// removes the last sent message and returns it
// (check hasSentMessages() before calling it) --> Saraha.cpp does the check
// Time: O(1) | Space: O(1) -> the last sent message is always on the top
Message User::undoLastSent()
{
    Message last = sent.top();
    sent.pop();
    return last;
}

// pops a copy of the stack (the real one is not changed),
// so the list is from latest to oldest
// Time: O(n) | Space: O(n) -> n = number of sent messages; copies the stack and pops all of it
vector<Message> User::getSentList() const
{
    vector<Message> list;
    stack<Message> temp(sent); //declerating a new variable temp and put a copy of the stack in it

    while (!temp.empty())
    {
        list.push_back(temp.top());
        temp.pop();
    }
    return list;
}

// ------------------------- received messages (vector) 

// Time: O(1) | Space: O(1) -> push_back at the end of the vector
void User::addReceived(const Message &m)
{
    received.push_back(m); //vector 
}

// sequential search: returns the index of the message, or -1 if not found
// Time: O(n) | Space: O(1) -> n = number of received messages; sequential search (not sorted by ID)
int User::searchReceived(int messageID) const //binary search is not possible here because received is ordered by arrival, not by ID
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
// Time: O(n) | Space: O(1) -> n = number of received messages; search O(n), then erase shifts the rest left O(n)
void User::removeReceived(int messageID)
{
    int index = searchReceived(messageID);

    if (index != -1)
    {
        received.erase(received.begin() + index);
    }
}

// Time: O(1) | Space: O(1) -> the vector keeps its size
int User::countReceived() const
{
    return received.size();
}

// sequential search that does not stop at the first match:
// returns every message that came from senderID (0 = from everyone)
// Time: O(n) | Space: O(n) -> n = number of received messages; checks every one, the result can have all of them
vector<Message> User::getReceivedFrom(int senderID) const
{
    vector<Message> list;
    int n = received.size();

    for (int i = 0; i < n; i++)
    {
        if (senderID == 0 || received[i].senderID == senderID)
        {
            list.push_back(received[i]);
        }
    }
    return list;
}

// -------------------- favorite messages (queue) 

// Time: O(n) | Space: O(n) -> n = number of favorites; copies the queue and checks each one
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
//You can only favorite a message you received. The ID is used to find the full message, and a copy of it goes into the queue
// Time: O(n) | Space: O(1) -> n = number of received messages; searchReceived O(n), then push at the rear O(1)
void User::addFavorite(int messageID)
{
    int index = searchReceived(messageID);

    if (index != -1)
    {
        favorites.push(received[index]);
    }
}

// Time: O(1) | Space: O(1)
bool User::hasFavorites() const
{
    return !favorites.empty();
}

// removes the oldest favorite (the front) and returns it
// (check hasFavorites() before calling it) saraha.cpp do it
// Time: O(1) | Space: O(1) -> the oldest favorite is always at the front
Message User::removeOldestFavorite()
{
    Message oldest = favorites.front();
    favorites.pop();
    return oldest;
}

// used when the sender undoes a message that is in the favorites:
// each message is taken from the front and pushed again at the rear,
// except the removed one, so the others keep their order
// Time: O(n) | Space: O(1) -> n = number of favorites; one full rotation of the queue
void User::removeFavorite(int messageID)
{
    int n = favorites.size();

    for (int i = 0; i < n; i++)
    {
        Message m = favorites.front();
        favorites.pop();

        if (m.messageID != messageID)// not the one to delete
        {
            favorites.push(m);
        }
    }
}

// pops a copy of the queue (the real one is not changed),
// so the list is from oldest to newest favorite
// Time: O(n) | Space: O(n) -> n = number of favorites; copies the queue and pops all of it
vector<Message> User::getFavoritesList() const
{
    vector<Message> list;
    queue<Message> temp(favorites);

    while (!temp.empty())
    {
        list.push_back(temp.front());
        temp.pop();
    }
    return list;
}

//The problem: you can only see the top of a stack/ the back of the queue. To show all sent messages, you have to pop them.
