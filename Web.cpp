#define _WIN32_WINNT 0x0A00   // httplib needs Windows 10 or later
#include <cstdlib>
#include "httplib.h"
#include "Saraha.h"
using namespace std;
using namespace httplib;

// the web version: every button sends a form to the server, the server calls
// Saraha (the same functions as the console) and sends back a new page

Saraha app;
int currentID = 0;   // the logged in user (0 = nobody), one user at a time
string notice;       // the result of the last action, shown at the top

// ==================== small HTML helpers ====================

// the text of the users can contain < or >, so it is changed before showing it
string escape(const string &s)
{
    string result;
    int n = s.size();

    for (int i = 0; i < n; i++)
    {
        if (s[i] == '<') result += "&lt;";
        else if (s[i] == '>') result += "&gt;";
        else if (s[i] == '&') result += "&amp;";
        else if (s[i] == '\'') result += "&#39;";
        else result += s[i];
    }
    return result;
}

string field(const string &name, const string &placeholder, const string &type)
{
    return "<input name='" + name + "' type='" + type + "' placeholder='" + placeholder + "' required>";
}

string form(const string &action, const string &fields, const string &button)
{
    return "<form method='post' action='" + action + "'>" + fields
         + "<button>" + button + "</button></form>";
}

string card(const string &title, const string &body)
{
    return "<section class='card'><h2>" + title + "</h2>" + body + "</section>";
}

// sent = show the receiver, otherwise the sender; star = add a favorite button
string messageList(const vector<Message> &messages, bool sent, bool star)
{
    if (messages.empty())
    {
        return "<p class='empty'>No messages.</p>";
    }

    string html = "<ul class='messages'>";
    int n = messages.size();

    for (int i = 0; i < n; i++)
    {
        string id = to_string(messages[i].messageID);
        string other = sent ? "to ID " + to_string(messages[i].receiverID)
                            : "from ID " + to_string(messages[i].senderID);

        html += "<li><small>#" + id + " &middot; " + other + "</small>" + escape(messages[i].text);
        if (star)
        {
            html += form("/favorite", "<input type='hidden' name='id' value='" + id + "'>", "&#9733;");
        }
        html += "</li>";
    }
    return html + "</ul>";
}

string contactList(const vector<int> &contacts)
{
    string html = "<p class='chips'>";
    int n = contacts.size();

    for (int i = 0; i < n; i++)
    {
        html += "<span>ID " + to_string(contacts[i]) + "</span>";
    }
    return n == 0 ? "<p class='empty'>No contacts.</p>" : html + "</p>";
}

// ==================== the pages ====================

string page(const string &body)
{
    string html = "<!DOCTYPE html><html><head><meta charset='utf-8'><title>Saraha</title>"
                  "<link rel='stylesheet' href='/static/style.css'></head><body>";
    if (notice != "")
    {
        html += "<p class='notice'>" + escape(notice) + "</p>";
        notice = "";
    }
    return html + body + "</body></html>";
}

string loginPage()
{
    return "<h1 class='logo'>Saraha</h1><p class='tagline'>Say it honestly. Stay anonymous.</p>"
           "<main class='auth'>"
         + card("Login", form("/login", field("id", "Your ID", "number")
                + field("password", "Password", "password"), "Login"))
         + card("Register", form("/register", field("username", "Username", "text")
                + field("password", "Password", "password"), "Create account"))
         + "</main>";
}

// from = show the received messages of this contact (0 = all)
// of = show the contacts of this user (0 = none)
string homePage(User &user, int from, int of)
{
    string html = "<header><h1 class='logo'>Saraha</h1><span>" + escape(user.getUsername())
                + " &middot; ID " + to_string(user.getID()) + " &middot; "
                + to_string(user.countReceived()) + " received</span>"
                + form("/logout", "", "Logout") + "</header><main>";

    string contacts = contactList(user.getContacts())
                    + form("/add", field("id", "User ID", "number"), "Add")
                    + form("/delete", field("id", "User ID", "number"), "Delete")
                    + form("/search", field("id", "User ID", "number"), "Search")
                    + "<form method='get' action='/'>" + field("of", "Any user's ID", "number")
                    + "<button>View contacts</button></form>";
    if (of != 0)
    {
        contacts += app.userExists(of)
                  ? "<p>Contacts of ID " + to_string(of) + ":</p>" + contactList(app.getUser(of).getContacts())
                  : "<p class='empty'>There is no user with this ID.</p>";
    }
    html += card("Contacts", contacts);

    html += card("Send a message", form("/send", field("to", "Contact ID", "number")
                 + "<textarea name='text' placeholder='Write something nice...' required></textarea>", "Send")
                 + form("/undo", "", "Undo the last message"));

    string received = "<form method='get' action='/'>" + field("from", "Contact ID (0 = all)", "number")
                    + "<button>Filter</button></form>";
    if (from != 0 && user.searchContact(from) == -1)
    {
        received += "<p class='empty'>NOT FOUND: ID " + to_string(from) + " is not in your contacts.</p>";
    }
    else
    {
        received += messageList(user.getReceivedFrom(from), false, true);
    }
    html += card("Received", received);

    html += card("Sent (latest first)", messageList(user.getSentList(), true, false));

    html += card("Favorites", messageList(user.getFavoritesList(), false, false)
                 + form("/unfavorite", "", "Remove the oldest"));

    html += card("Change password", form("/password", field("old", "Current password", "password")
                 + field("new", "New password", "password"), "Change"));

    return html + "</main>";
}

// ==================== reading the forms ====================

string text(const Request &req, const string &name)
{
    return req.get_param_value(name);
}

// atoi gives 0 if the text is not a number
int number(const Request &req, const string &name)
{
    return atoi(text(req, name).c_str());
}

User &me()
{
    return app.getUser(currentID);
}

// saves the result and sends the browser back to the home page
void done(Response &res, const string &result)
{
    notice = result;
    res.set_redirect("/");
}

// ==================== one function for each button ====================

void showHome(const Request &req, Response &res)
{
    string body = currentID == 0 ? loginPage() : homePage(me(), number(req, "from"), number(req, "of"));
    res.set_content(page(body), "text/html");
}

void registerUser(const Request &req, Response &res)
{
    done(res, app.registerUser(text(req, "username"), text(req, "password")));
}

void login(const Request &req, Response &res)
{
    int id = number(req, "id");

    if (app.login(id, text(req, "password")))
    {
        currentID = id;
        done(res, "Welcome " + me().getUsername() + "!");
    }
    else
    {
        done(res, "Wrong ID or password.");
    }
}

void logout(const Request &, Response &res)
{
    currentID = 0;
    done(res, "Logged out.");
}

void addContact(const Request &req, Response &res)
{
    done(res, app.addContact(me(), number(req, "id")));
}

void deleteContact(const Request &req, Response &res)
{
    done(res, app.deleteContact(me(), number(req, "id")));
}

void searchContact(const Request &req, Response &res)
{
    done(res, app.searchContact(me(), number(req, "id")));
}

void sendMessage(const Request &req, Response &res)
{
    done(res, app.sendMessage(me(), number(req, "to"), text(req, "text")));
}

void undoMessage(const Request &, Response &res)
{
    done(res, app.undoMessage(me()));
}

void addFavorite(const Request &req, Response &res)
{
    done(res, app.addToFavorites(me(), number(req, "id")));
}

void removeFavorite(const Request &, Response &res)
{
    done(res, app.removeFromFavorites(me()));
}

void changePassword(const Request &req, Response &res)
{
    done(res, app.changePassword(me(), text(req, "old"), text(req, "new")));
}

// runs before every request: the user buttons need someone to be logged in
Server::HandlerResponse checkLogin(const Request &req, Response &res)
{
    if (currentID == 0 && req.method == "POST" && req.path != "/login" && req.path != "/register")
    {
        done(res, "Please login first.");
        return Server::HandlerResponse::Handled;
    }
    return Server::HandlerResponse::Unhandled;
}

int main()
{
    Server server;

    server.set_mount_point("/static", "web");   // the files in the web folder (style.css)
    server.set_pre_routing_handler(checkLogin);

    server.Get("/", showHome);
    server.Post("/register", registerUser);
    server.Post("/login", login);
    server.Post("/logout", logout);
    server.Post("/add", addContact);
    server.Post("/delete", deleteContact);
    server.Post("/search", searchContact);
    server.Post("/send", sendMessage);
    server.Post("/undo", undoMessage);
    server.Post("/favorite", addFavorite);
    server.Post("/unfavorite", removeFavorite);
    server.Post("/password", changePassword);

    cout << "Saraha is running: open http://localhost:8080 in your browser" << endl;
    cout << "(press Ctrl+C here to stop it)" << endl;
    server.listen("localhost", 8080);
    return 0;
}
