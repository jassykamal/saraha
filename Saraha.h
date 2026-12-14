#ifndef SARAHA_H
#define SARAHA_H

#include <string>
#include <vector>
#include "User.h"
using namespace std;

class Saraha
{
public:
    Saraha();
    void run();   // loads the data and shows the main menu

private:
    // IDs are 1, 2, 3, ... with no gaps, so user ID x is at index x - 1
    vector<User> users;
    int nextMessageID;

    // helpers
    bool userExists(int id) const;
    User &getUser(int id);
    bool usernameExists(const string &username) const;

    // main menu
    void registerUser();
    void login();

    // user menu (user = the one who is logged in)
    void userMenu(User &user);
    void addContact(User &user);
    void deleteContact(User &user);
    void sendMessage(User &user);
    void undoMessage(User &user);
    void searchContact(const User &user);
    void viewContacts(const User &user);
    void viewReceived(const User &user);
    void addToFavorites(User &user);
    void removeFromFavorites(User &user);
    void changePassword(User &user);

    // files (in SarahaFiles.cpp)
    void loadData();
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
