#ifndef SARAHA_H
#define SARAHA_H

#include <string>
#include <map>
#include "User.h"
using namespace std;

class Saraha
{
public:
    Saraha();
    void run();   // loads the data and shows the main menu

private:
    map<int, User> users;   // key = user ID
    int nextUserID;
    int nextMessageID;

    // helpers
    bool userExists(int id) const;
    bool usernameExists(const string &username) const;

    // main menu
    void registerUser();
    void login();

    // user menu (user = the one who is logged in)
    void userMenu(User &user);
    void addContact(User &user);
    void sendMessage(User &user);
    void undoMessage(User &user);
    void searchContact(const User &user);
    void viewContacts(const User &user);
    void viewReceived(const User &user);
    void addToFavorites(User &user);
    void removeFromFavorites(User &user);

    // files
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
