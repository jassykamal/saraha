#include "Saraha.h"
#include "Input.h"
using namespace std;

// the actions of the Saraha class (the files are in SarahaFiles.cpp)

// the order is important: the messages need the users,
// and the favorites need the messages
Saraha::Saraha()
{
    nextMessageID = 1;
    loadUsers();
    loadContacts();
    loadMessages();
    loadFavorites();
}

// the IDs are 1 to users.size(), so checking the range is enough: O(1)
bool Saraha::userExists(int id) const
{
    return id >= 1 && id <= (int)users.size();
}

// user ID x is at index x - 1 (check userExists() before calling it)
User &Saraha::getUser(int id)
{
    return users[id - 1];
}

// the vector is ordered by ID, not by username, so this is a sequential search
bool Saraha::usernameExists(const string &username) const
{
    int n = users.size();

    for (int i = 0; i < n; i++)
    {
        if (users[i].getUsername() == username)
        {
            return true;
        }
    }
    return false;
}

// ==================== register / login ====================

string Saraha::registerUser(const string &username, const string &password)
{
    if (isBlank(username) || isBlank(password))
    {
        return "The username and the password can't be empty.";
    }
    if (username.find('|') != string::npos)
    {
        return "The username can't contain '|'.";   // separator in the file
    }
    if (usernameExists(username))
    {
        return "This username is already taken.";
    }

    int id = users.size() + 1;       // the next free ID
    users.push_back(User(id, username, password));
    saveUsers();
    return "Registered successfully. Your ID is " + to_string(id) + " (use it to login).";
}

bool Saraha::login(int id, const string &password)
{
    return userExists(id) && getUser(id).checkPassword(password);
}

// ==================== contacts ====================

string Saraha::addContact(User &user, int contactID)
{
    if (contactID == user.getID())
    {
        return "You can't add yourself.";
    }
    if (!userExists(contactID))
    {
        return "There is no user with this ID.";
    }
    if (user.searchContact(contactID) != -1)
    {
        return "This user is already in your contacts.";
    }

    user.addContact(contactID);
    saveContacts();
    return "User ID " + to_string(contactID) + " added to your contacts.";
}

// the old messages with this contact are kept
string Saraha::deleteContact(User &user, int contactID)
{
    if (user.searchContact(contactID) == -1)
    {
        return "NOT FOUND";
    }

    user.removeContact(contactID);
    saveContacts();
    return "User ID " + to_string(contactID) + " removed from your contacts.";
}

// only the ID is shown, so the senders stay anonymous
string Saraha::searchContact(const User &user, int contactID) const
{
    if (user.searchContact(contactID) == -1)
    {
        return "NOT FOUND";
    }
    return "Found: user ID " + to_string(contactID) + " is in your contacts.";
}

// ==================== messages ====================

string Saraha::sendMessage(User &user, int receiverID, const string &text)
{
    if (user.searchContact(receiverID) == -1)
    {
        return "You can only send to your contacts.";
    }
    if (isBlank(text))
    {
        return "The message can't be empty.";
    }

    Message m;
    m.messageID = nextMessageID;
    m.senderID = user.getID();
    m.receiverID = receiverID;
    m.text = text;
    nextMessageID++;

    // the sender and the receiver each have a copy of the message
    user.addSent(m);
    getUser(receiverID).addReceived(m);
    saveMessages();
    return "Message #" + to_string(m.messageID) + " sent.";
}

string Saraha::undoMessage(User &user)
{
    if (!user.hasSentMessages())
    {
        return "No messages to undo.";
    }

    // remove it from the sender, then from the receiver
    Message m = user.undoLastSent();
    getUser(m.receiverID).removeReceived(m.messageID);
    getUser(m.receiverID).removeFavorite(m.messageID);
    saveMessages();
    saveFavorites();
    return "Message #" + to_string(m.messageID) + " to user ID " + to_string(m.receiverID)
         + " was undone: " + m.text;
}

// ==================== favorites ====================

string Saraha::addToFavorites(User &user, int messageID)
{
    if (user.searchReceived(messageID) == -1)
    {
        return "You have no received message with this ID.";
    }
    if (user.isFavorite(messageID))
    {
        return "This message is already in favorites.";
    }

    user.addFavorite(messageID);
    saveFavorites();
    return "Message #" + to_string(messageID) + " added to favorites.";
}

string Saraha::removeFromFavorites(User &user)
{
    if (!user.hasFavorites())
    {
        return "Favorites is empty.";
    }

    Message m = user.removeOldestFavorite();
    saveFavorites();
    return "Message #" + to_string(m.messageID) + " removed from favorites: " + m.text;
}

// ==================== password ====================

string Saraha::changePassword(User &user, const string &oldPassword, const string &newPassword)
{
    if (!user.checkPassword(oldPassword))
    {
        return "Wrong password.";
    }
    if (isBlank(newPassword))
    {
        return "The password can't be empty.";
    }

    user.setPassword(newPassword);
    saveUsers();
    return "Password changed.";
}
