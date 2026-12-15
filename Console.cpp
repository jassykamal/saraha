#include <iostream>
#include "Saraha.h"
#include "Input.h"
using namespace std;

// the console version: reads the input, calls Saraha, prints the result

// only the ID of the other user is shown (anonymous)
// Time: O(n) | Space: O(1) -> n = size of the list; prints each message once
void printMessages(const vector<Message> &messages, bool sent)
{
    int n = messages.size();

    if (n == 0)
    {
        cout << "No messages." << endl;
    }
    for (int i = 0; i < n; i++)
    {
        cout << "Message #" << messages[i].messageID;
        if (sent)
        {
            cout << " to user ID " << messages[i].receiverID;
        }
        else
        {
            cout << " from user ID " << messages[i].senderID;
        }
        cout << ": " << messages[i].text << endl;
    }
}

// Time: O(n) | Space: O(1) -> n = contacts of the chosen user; prints each one, the list is a reference (no copy)
void viewContacts(Saraha &app, const User &user)
{
    cout << "(Enter your own ID, " << user.getID() << ", to view your contacts)" << endl;
    int id = readInt("User ID: ");

    if (!app.userExists(id))
    {
        cout << "There is no user with this ID." << endl;
        return;
    }

    const vector<int> &contacts = app.getUser(id).getContacts();
    int n = contacts.size();

    cout << "Contacts of user ID " << id << ": " << n << endl;
    for (int i = 0; i < n; i++)
    {
        cout << "User ID " << contacts[i] << endl;   // no username (anonymous)
    }
}

// Time: O(n) | Space: O(n) -> n = received messages; binary search on the contacts, then getReceivedFrom O(n)
void viewReceived(const User &user)
{
    int senderID = readInt("ID of the contact (0 = all senders): ");

    if (senderID != 0 && user.searchContact(senderID) == -1)
    {
        cout << "NOT FOUND: user ID " << senderID << " is not in your contacts." << endl;
    }
    else
    {
        printMessages(user.getReceivedFrom(senderID), false);
    }
}

// Time and Space: each choice costs the same as the function it calls
void userMenu(Saraha &app, User &user)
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
            cout << app.addContact(user, readInt("ID of the user to add: ")) << endl;
        }
        else if (choice == 2)
        {
            int receiverID = readInt("ID of the receiver: ");
            string text = readLine("Message: ");
            cout << app.sendMessage(user, receiverID, text) << endl;
        }
        else if (choice == 3)
        {
            cout << app.undoMessage(user) << endl;
        }
        else if (choice == 4)
        {
            cout << app.searchContact(user, readInt("ID of the contact: ")) << endl;
        }
        else if (choice == 5)
        {
            viewContacts(app, user);
        }
        else if (choice == 6)
        {
            printMessages(user.getSentList(), true);
        }
        else if (choice == 7)
        {
            viewReceived(user);
        }
        else if (choice == 8)
        {
            printMessages(user.getReceivedFrom(0), false);   // so the user sees the IDs
            cout << app.addToFavorites(user, readInt("ID of the message: ")) << endl;
        }
        else if (choice == 9)
        {
            cout << app.removeFromFavorites(user) << endl;
        }
        else if (choice == 10)
        {
            printMessages(user.getFavoritesList(), false);
        }
        else if (choice == 11)
        {
            cout << app.deleteContact(user, readInt("ID of the contact to delete: ")) << endl;
        }
        else if (choice == 12)
        {
            string oldPassword = readLine("Current password: ");
            string newPassword = readLine("New password: ");
            cout << app.changePassword(user, oldPassword, newPassword) << endl;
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

// Time: each choice costs the same as the function it calls | Space: O(n) -> n = all the data; Saraha app holds it in memory
int main()
{
    Saraha app;  //This is the whole "brain," created once. The constructor runs here and loads the 4 .txt files. app lives until the program ends.

    while (true)
    {
        cout << endl << "===== Modified Saraha =====" << endl;
        cout << "1) Register" << endl;
        cout << "2) Login" << endl;
        cout << "3) Exit" << endl;
        int choice = readInt("Enter your choice: ");

        if (choice == 1)
        {
            string username = readLine("Username: ");
            string password = readLine("Password: ");
            cout << app.registerUser(username, password) << endl;
        }
        else if (choice == 2)
        {
            int id = readInt("ID: ");
            string password = readLine("Password: ");

            if (app.login(id, password))
            {
                cout << "Welcome " << app.getUser(id).getUsername() << "!" << endl;
                userMenu(app, app.getUser(id));
            }
            else
            {
                cout << "Wrong ID or password." << endl;
            }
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
    return 0;
}
