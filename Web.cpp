#define _WIN32_WINNT 0x0A00   // httplib needs Windows 10 or later
#include <cstdlib> // for atoi
#include "httplib.h"
#include "Saraha.h"
using namespace std;
using namespace httplib;

// the web version: every button sends a form to the server, the server calls
// Saraha (the same functions as the console) and sends back a new page

Saraha app;
int currentID = 0;   // the logged in user (0 = nobody), one user at a time
string notice;       // the result of the last action, shown at the top

// ------------------------ small HTML helpers 

// the text of the users can contain < or >, so it is changed before showing it
// Time: O(n) | Space: O(n) -> n = length of the text; checks each character once, builds a new string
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

// Time: O(1) | Space: O(1) -> joins a few short strings
string field(const string &name, const string &placeholder, const string &type)
{
    return "<input name='" + name + "' type='" + type + "' placeholder='" + placeholder + "' required>";
}

// Time: O(n) | Space: O(n) -> n = total length of the joined strings
string form(const string &action, const string &fields, const string &button)
{
    return "<form method='post' action='" + action + "'>" + fields
         + "<button>" + button + "</button></form>";
}

// Time: O(n) | Space: O(n) -> n = total length of the joined strings
string card(const string &title, const string &body)
{
    return "<section class='card'><h2>" + title + "</h2>" + body + "</section>";
}

// sent = show the receiver, otherwise the sender; star = add a favorite button
// Time: O(n) | Space: O(n) -> n = messages in the list; one <li> per message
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

// Time: O(n) | Space: O(n) -> n = contacts in the list; one <span> per contact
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

// Time: O(n) | Space: O(n) -> n = length of the page; copies the body into it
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

// Time: O(1) | Space: O(1) -> fixed text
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
// Time: O(n) | Space: O(n) -> n = the user's contacts + sent + received + favorites; every list is put in the page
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

// Time: O(1) | Space: O(n) -> n = length of the text; a form has only 1 to 3 fields, the text is copied
string text(const Request &req, const string &name)
{
    return req.get_param_value(name);
}

// atoi gives 0 if the text is not a number
// Time: O(1) | Space: O(1) -> a number has only a few digits
int number(const Request &req, const string &name)
{
    return atoi(text(req, name).c_str());
}

// Time: O(1) | Space: O(1) -> getUser is a direct index
User &me()
{
    return app.getUser(currentID); // "the logged-in user", fresh on every click
}

// saves the result and sends the browser back to the home page
// Time: O(1) | Space: O(1) -> saves a short text and sets the redirect
void done(Response &res, const string &result)
{
    notice = result; // remember the result text for the next page
    res.set_redirect("/");
}


// This is how every action ends. The pattern is called Post/Redirect/Get:

// The browser sends POST /send.
// The server does the action and answers "redirect to /".
// The browser does GET /, and the page shows the notice.
// ==================== one function for each button ====================

// Time: O(n) | Space: O(n) -> n = same as homePage (loginPage is O(1))
void showHome(const Request &req, Response &res)
{
    string body = currentID == 0 ? loginPage() : homePage(me(), number(req, "from"), number(req, "of"));
    res.set_content(page(body), "text/html");
}

// Time: O(n) | Space: O(1) -> n = number of users; same as app.registerUser
void registerUser(const Request &req, Response &res)
{
    done(res, app.registerUser(text(req, "username"), text(req, "password")));
}

// Time: O(1) | Space: O(1) -> same as app.login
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

// Time: O(1) | Space: O(1)
void logout(const Request &, Response &res)
{
    currentID = 0;
    done(res, "Logged out.");
}

// Time: O(n) | Space: O(1) -> n = all contacts of all users; same as app.addContact
void addContact(const Request &req, Response &res)
{
    done(res, app.addContact(me(), number(req, "id")));
}

// Time: O(n) | Space: O(1) -> n = all contacts of all users; same as app.deleteContact
void deleteContact(const Request &req, Response &res)
{
    done(res, app.deleteContact(me(), number(req, "id")));
}

// Time: O(log n) | Space: O(1) -> n = contacts of the user; same as app.searchContact
void searchContact(const Request &req, Response &res)
{
    done(res, app.searchContact(me(), number(req, "id")));
}

// Time: O(n^2) worst | Space: O(n) -> n = all messages; same as app.sendMessage
void sendMessage(const Request &req, Response &res)
{
    done(res, app.sendMessage(me(), number(req, "to"), text(req, "text")));
}

// Time: O(n^2) worst | Space: O(n) -> n = all messages; same as app.undoMessage
void undoMessage(const Request &, Response &res)
{
    done(res, app.undoMessage(me()));
}

// Time: O(n) | Space: O(n) -> n = all messages; same as app.addToFavorites
void addFavorite(const Request &req, Response &res)
{
    done(res, app.addToFavorites(me(), number(req, "id")));
}

// Time: O(n) | Space: O(n) -> n = all favorites; same as app.removeFromFavorites
void removeFavorite(const Request &, Response &res)
{
    done(res, app.removeFromFavorites(me()));
}

// Time: O(n) | Space: O(1) -> n = number of users; same as app.changePassword
void changePassword(const Request &req, Response &res)
{
    done(res, app.changePassword(me(), text(req, "old"), text(req, "new")));
}

// runs before every request: the user buttons need someone to be logged in
// Time: O(1) | Space: O(1) -> a few comparisons

//This runs before every request, because main registers it as a "pre-routing handler."
Server::HandlerResponse checkLogin(const Request &req, Response &res)
{
    if (currentID == 0 && req.method == "POST" && req.path != "/login" && req.path != "/register")
    {
        done(res, "Please login first.");
        return Server::HandlerResponse::Handled;
    }
    return Server::HandlerResponse::Unhandled;
}


//Why is it needed? Without it, me() would call getUser(0), which is users[-1] and a crash.
// Server::HandlerResponse is a type from httplib with two possible values:

// Handled: "I already answered; don't call the button's function."
// Unhandled: "carry on as normal."
// The :: reaches inside: the value Handled that belongs to HandlerResponse, which belongs to Server

// Time: O(1) to set up, then each request costs its handler | Space: O(n) -> n = all the data; Saraha app holds it in memory
int main()
{
    Server server;      // create the web server object

    server.set_mount_point("/static", "web");   // the files in the web folder (style.css)   // serve the files of the "web" folder
    server.set_pre_routing_handler(checkLogin);  //// run checkLogin before everything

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




// Summary: one full click, Send

// 1. You type "to=2, text=hi" and click Send
// 2. Browser ──► POST /send  (to=2, text=hi)
// 3. checkLogin: someone is logged in → Unhandled → continue
// 4. routing table: POST /send → sendMessage(req, res)
// 5. app.sendMessage(me(), 2, "hi")  → saves messages.txt → returns "Message #4 sent."
// 6. done(): notice = "Message #4 sent." + redirect to /
// 7. Browser ──► GET /
// 8. showHome → page(homePage(...)) → HTML string, notice shown once
// 9. Browser displays the new page