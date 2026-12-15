#ifndef SARAHA_H
#define SARAHA_H

#include <string>
#include <vector>
#include "User.h" // Saraha holds Users, so it needs to know what a User is
using namespace std;

// all the users and the actions on them, with no input or output:
// each action returns its result as a string, so the console and the
// web page can show it in their own way
class Saraha
{
public:
    Saraha();   // loads the data from the .txt files

    bool userExists(int id) const;
    User &getUser(int id); //it returns the real user inside the vector not a copy

    string registerUser(const string &username, const string &password);
    bool login(int id, const string &password);

    string addContact(User &user, int contactID); //User &use, is the logged in user, passed by ref
    string deleteContact(User &user, int contactID);
    string searchContact(const User &user, int contactID) const;
    string sendMessage(User &user, int receiverID, const string &text);
    string undoMessage(User &user);
    string addToFavorites(User &user, int messageID);
    string removeFromFavorites(User &user);
    string changePassword(User &user, const string &oldPassword, const string &newPassword);

private:
    // IDs are 1, 2, 3, ... with no gaps, so user ID x is at index x - 1
    vector<User> users; //all users of the app
    int nextMessageID; //the id the next new message will get

    bool usernameExists(const string &username) const;

    // files (in SarahaFiles.cpp)
    void loadUsers();
    void loadContacts();
    void loadMessages();
    void loadFavorites();
    void saveUsers() const;
    void saveContacts() const;
    void saveMessages() const;
    void saveFavorites() const;
};

#endif
