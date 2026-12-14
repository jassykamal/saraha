#include <iostream>
#include "Saraha.h"
#include "Input.h"
using namespace std;

// the menus of the Saraha class (the files are in SarahaFiles.cpp)

// ==================== main menu ====================

Saraha::Saraha()
{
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

    int id = users.size() + 1;       // the next free ID
    users.push_back(User(id, username, password));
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

    if (!getUser(id).checkPassword(password))
    {
        cout << "Wrong password." << endl;
        return;
    }

    cout << "Welcome " << getUser(id).getUsername() << "!" << endl;
    userMenu(getUser(id));
}

// ==================== user menu ====================

void Saraha::userMenu(User &user)
{
    while (true)
    {
        cout << endl << "===== " << user.getUsername()
             << " (ID " << user.getID() << ") =====" << endl;
        cout << "You have " << user.countReceived() << " received message(s)." << endl;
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
        cout << "11) Delete a contact" << endl;
        cout << "12) Change password" << endl;
        cout << "13) Logout" << endl;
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
            deleteContact(user);
        }
        else if (choice == 12)
        {
            changePassword(user);
        }
        else if (choice == 13)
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

// the old messages with this contact are kept
void Saraha::deleteContact(User &user)
{
    int contactID = readInt("ID of the contact to delete: ");

    if (user.searchContact(contactID) == -1)
    {
        cout << "NOT FOUND" << endl;
        return;
    }

    user.removeContact(contactID);
    saveContacts();
    cout << "User ID " << contactID << " removed from your contacts." << endl;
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
    getUser(receiverID).addReceived(m);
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
    getUser(m.receiverID).removeReceived(m.messageID);
    getUser(m.receiverID).removeFavorite(m.messageID);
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

    const vector<int> &contacts = getUser(id).getContacts();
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

    int senderID = readInt("ID of the contact (0 = all senders): ");

    if (senderID == 0)
    {
        user.viewAllReceived();
    }
    else if (user.searchContact(senderID) == -1)
    {
        cout << "NOT FOUND: user ID " << senderID << " is not in your contacts." << endl;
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

void Saraha::changePassword(User &user)
{
    string oldPassword = readLine("Current password: ");

    if (!user.checkPassword(oldPassword))
    {
        cout << "Wrong password." << endl;
        return;
    }

    string newPassword = readLine("New password: ");

    if (isBlank(newPassword))
    {
        cout << "The password can't be empty." << endl;
        return;
    }

    user.setPassword(newPassword);
    saveUsers();
    cout << "Password changed." << endl;
}
