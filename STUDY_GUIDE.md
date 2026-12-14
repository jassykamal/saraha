# Study Guide - Modified Saraha

## 1. The order to read the files

1. **`Message.h`**: one small struct. Everything else uses it.
2. **`User.h`**: look at the `private` part first. The four data structures are there.
3. **`User.cpp`**: the algorithms (binary search, insertion, stack, queue).
   **This is the most important file for the discussion.**
4. **`Input.h` / `Input.cpp`**: reading input safely.
5. **`Saraha.h`**: the vector of users and the list of functions.
6. **`Saraha.cpp`**: the actions (add a contact, send, undo, ...).
7. **`SarahaFiles.cpp`**: saving and loading the files (insertion sort is here).
8. **`Console.cpp`**: the console version (menus).
9. **`Web.cpp`** and **`web/style.css`**: the web version (see section 6).

The idea of the design: `User` takes care of **one user's data**.
`Saraha` takes care of **all the users**, the menus, and the files.

## 2. Which lecture is each part from?

| Part of the project | Lecture |
|---|---|
| `vector`, `push_back`, `[]` | 3 |
| `erase` | 4 |
| Putting a contact in its correct place, sorting messages before saving (insertion sort), big-O | 5 |
| Binary search on contacts, sequential search on received messages | 6 |
| Stack of sent messages | 7 |
| Queue of favorites, traversing a copy of it | 8 |
| Binary search tree (why we did **not** use one for the users) | 9 |
| `ofstream` / `ifstream` | Sheet 6, Q2 |

One thing is **not** in the slides, so be ready to explain it:
`cin.clear()`, which fixes `cin` after bad input (see `readInt` below).

## 3. Message.h

`Message` has `messageID`, `senderID`, `receiverID` and `text`.
It is a `struct` because it only holds data and has no functions.

`#ifndef / #define / #endif` stops the file from being included twice in the same
`.cpp`, which would give a "redefinition" error.

## 4. The User class

### Basic functions

- `User(id, username, password)`: creates a user.
- `getID`, `getUsername`, `getPassword`: return the private data.
- `checkPassword`: returns true if the entered password is correct.
- `setPassword`: changes the password (used by "change password").

### Contacts: sorted vector

**`addContact(contactID)`** is one step of insertion sort. Example: contacts are
`2 5 9` and we add `4`:

```
push_back(4):      2  5  9  4     (only to make a place at the end)
9 > 4, move it:    2  5  9  9
5 > 4, move it:    2  5  5  9
2 > 4? no, stop.
put 4 after 2:     2  4  5  9     (still sorted)
```

**`searchContact(contactID)`** is the lecture's `iterativeBinarySearch`. It returns the
index, or -1. Example: search for `9` in `2 4 5 9`:

```
low=0 high=3 -> mid=1 -> contacts[1]=4 < 9 -> search the right half (low=2)
low=2 high=3 -> mid=2 -> contacts[2]=5 < 9 -> search the right half (low=3)
low=3 high=3 -> mid=3 -> contacts[3]=9     -> found, return 3
```

If `low` becomes larger than `high`, nothing is left, so it returns -1.

**`removeContact(contactID)`** finds the contact with binary search, then `erase`s it.
`erase` moves the next contacts one position to the left, so the vector stays sorted.

**`getContacts()`** returns the vector as a `const` reference: no copy is made, and
the caller can't change it.

### Sent messages: stack

- `addSent(m)`: `push`.
- `hasSentMessages()`: true if the stack is not empty.
- `undoLastSent()`: saves `top()`, then `pop()`, and returns the message. We need both
  because `pop()` does not return anything.
- `getSentList()`: copies the stack and pops the copy into a vector, so the list is
  from latest to oldest. The real stack is not changed.

```
send #1, send #2, send #3        undo             view (pops the COPY)

   | #3 |  <- top                                 prints #2, then #1
   | #2 |                     | #2 |  <- top      the real stack still
   | #1 |                     | #1 |              has #2 and #1
   +----+                     +----+
```

### Received messages: vector

- `addReceived(m)`: `push_back`.
- `searchReceived(messageID)`: sequential search, returns the index or -1.
- `removeReceived(messageID)`: finds the message, then uses `erase`. The elements after
  it move one position to the left. Used when the **sender** does undo.
- `countReceived()`: returns `size()`, shown at the top of the menu.
- `getReceivedFrom(senderID)`: returns the messages of this sender (0 = all of them).
  It is a sequential search that does **not** stop at the first
  match, because we want all the messages of that sender.

The `User` class never prints anything. It returns lists, and the console or the web
page shows them. Both show only the **ID** of the sender, so he stays anonymous.

### Favorites: queue

- `isFavorite(messageID)`: pops a copy, looking for the message. It stops the same
  message from being added twice.
- `addFavorite(messageID)`: finds the received message and `push`es it.
- `hasFavorites()`: true if the queue is not empty.
- `removeOldestFavorite()`: saves `front()`, then `pop()`, and returns it.
- `getFavoritesList()`: copies the queue and pops the copy into a vector, from oldest
  to newest (Lecture 8, "Queue traversal").

```
add #4, add #1, add #2:      front -> | #4 | #1 | #2 | <- rear
remove the oldest:           front -> | #1 | #2 | <- rear
```

The oldest is #4, because it was **added to favorites** first. The message number
does not matter.

- `removeFavorite(messageID)`: used when the sender undoes a message that the receiver
  has in favorites. A queue can't remove from the middle, so we take every message from
  the front and push it again at the rear, except the one we don't want. Example,
  remove #1:

```
start:            | #4 | #1 | #2 |
#4 goes to rear:  | #1 | #2 | #4 |
#1 is dropped:    | #2 | #4 |
#2 goes to rear:  | #4 | #2 |        (the order is the same as before)
```

`n` is saved before the loop, so the loop runs exactly once for each message.

## 5. The Saraha class

`Saraha` has **no `cin` and no `cout`**. Each action takes its input as parameters and
returns its result as a string, for example `sendMessage(user, 2, "hi")` returns
`"Message #5 sent."`. This is why the console and the web page can use the same code.

### Reading input (`Input.cpp`, functions outside the class)

- `isBlank(s)`: true if the string is empty or has only spaces.
- `readLine(prompt)`: reads a whole line using `getline`, so the text can have spaces.
- `readInt(prompt)`: reads a number and asks again until it is valid. If the user
  types `abc`:
  1. `cin >> value` fails, and `cin` stops working.
  2. `cin.clear()` makes it work again.
  3. `getline` throws `abc` away. Without this step, `cin` reads the same `abc` again
     and the loop never ends.

  After a correct number, `getline` also removes the rest of the line. Without it, the
  next `readLine` would read an empty line.
- `stopIfInputEnded()`: if the input is closed (Ctrl+Z), the program stops. Without it,
  `readInt` would repeat forever.

### Actions

- The constructor loads the four files. The order matters: contacts and messages need
  the users, and favorites need the messages.
- `userExists(id)`: the IDs are 1 to `users.size()`, so checking the range is enough.
- `getUser(id)`: returns `users[id - 1]` by reference, because ID 1 is at index 0.
- `usernameExists(username)`: sequential search on all the users.
- `registerUser(username, password)`: checks them, gives the next ID
  (`users.size() + 1`), `push_back`s the user, and saves.
- `login(id, password)`: true if the ID exists and the password is correct.
- `addContact`, `deleteContact`, `searchContact`, `sendMessage`, `undoMessage`,
  `addToFavorites`, `removeFromFavorites`, `changePassword`: each one checks for errors,
  calls the function in `User`, saves, and returns the result. The user is passed by
  **reference** (`&`), so changes are made to the real user in the vector.

Only IDs are shown and never usernames, to keep the senders anonymous.

What happens when user 1 sends "hello" to user 2:

```
                      Message {7, 1, 2, "hello"}
                         /                  \
user 1: sent  (push on the top)    user 2: received  (push_back)
```

Undo does the opposite: `pop` from user 1, then find message 7 **by its ID** in user 2
and remove it. The ID is needed because other users may have sent messages to user 2
after it, so it may not be the last one in his vector.

### Files (`SarahaFiles.cpp`)

- `saveUsers()` and `saveContacts()`: walk through the vector and write each line.
- `saveMessages()`: popping a stack gives the **newest** first, but the file must start
  with the **oldest**. So all the messages are collected in one vector, then
  `sortByID` sorts them by message ID with **insertion sort**. IDs increase with time,
  so this is from oldest to newest.
- `saveFavorites()`: pops a copy of each queue. This already gives the oldest first.
- `checkFile()`: prints an error if a file can't be written.

`nextMessageID` is not saved. When loading, it becomes the largest ID found + 1.
The next user ID is not stored at all: it is always `users.size() + 1`.

## 6. The two versions: console and web page

**`Console.cpp`** has `main()` and the menus. It reads with `readInt` / `readLine`, calls
`Saraha`, and prints the result with `cout`. For example, choice 1 is:
`cout << app.addContact(user, readInt("ID of the user to add: ")) << endl;`

**`Web.cpp`** does the same job for the browser. The idea is exactly the console menu:

| Console | Web |
|---|---|
| The user types a choice | The user clicks a button, the browser asks for a path, e.g. `/send` |
| `readInt` / `readLine` | `number(req, "to")` / `text(req, "text")` read the fields of the form |
| `cout << result` | `done(res, result)` keeps the result and shows the page again with it on top |
| The `while (true)` menu loop | `server.listen("localhost", 8080)` waits for clicks forever |
| `if (choice == 2) sendMessage...` | `server.Post("/send", sendMessage);` connects a path to its function |

From `httplib.h` we only use: `Server`, `server.Get` / `server.Post` (connect a path to a
function), `req.get_param_value` (read a form field), `res.set_content` (send a page),
`res.set_redirect` (go back to the home page), `set_mount_point` (send the files in the
`web` folder, like `style.css`), and `listen`. We use it like we use the STL: we know
what each function does, not how it is written inside.

The rest of `Web.cpp`:
- `currentID`: the logged in user (0 = nobody). Like the console, one user at a time.
- `notice`: the result of the last button, shown at the top of the next page.
- `escape(s)`: a message like `<b>hi</b>` would change the page, so `<` becomes `&lt;`
  and the browser shows it as text.
- `field`, `form`, `card`, `messageList`, `contactList`: build small pieces of HTML as
  strings, so the same HTML is not written many times.
- `page`, `loginPage`, `homePage`: build the whole page. The home page reads `from`
  (filter the received messages) and `of` (view the contacts of a user) from the address,
  e.g. `/?from=3`.
- One small function for each button, e.g. `sendMessage` calls `app.sendMessage` and
  `done`.
- `checkLogin`: runs before every request, so nobody can use the buttons without login.

There is no JavaScript: every button is a normal HTML `<form>`.

## 7. Try it yourself

1. Register 2 users, add a contact, send 3 messages, and open `messages.txt`.
2. Undo one message and open the file again.
3. Close the program, run it again, and undo. It must remove the latest message.
4. Change `contacts[j] > contactID` to `<` in `addContact`, add 3 contacts, and search
   for them. See how binary search fails when the data is not sorted as it expects.
   (Then change it back.)

## 8. Likely discussion questions

**1. Why did you use a stack for the sent messages?**
Undo removes the last message sent, and a stack is LIFO. `pop` is O(1). It also gives
the order "latest to oldest" directly.

**2. Why a vector for the users and not your own BST from Sheet 9?**
The IDs are 1, 2, 3, ... with no gaps, so user x is at index x - 1 and finding him is
O(1). In a simple BST, each new ID goes to the right, so the tree becomes like a linked
list and searching is O(n).

**3. Why a queue for the favorites?**
We remove the oldest, which is the first one added: FIFO. `pop` is O(1).

**4. Why must the contacts be sorted?**
Binary search decides to go left or right by comparing with the middle. This works only
if the data is sorted.

**5. What is the complexity of adding a contact?**
O(c). In the worst case the new ID is the smallest, so all the contacts move one
position. Searching is O(log c).

**6. Why not call a sort function after each `push_back`?**
The vector is already sorted except for one element. One step of insertion sort is O(c),
but sorting everything again with insertion sort is O(c²) in the worst case.

**7. Why not use a `list` for the contacts?**
A list has no `[]`, so reaching the middle element is O(c) and binary search loses its
speed.

**8. Why do you copy the stack before printing it?**
A stack has no iterators. The only way to see all its elements is to pop them, and that
would destroy the real one. The cost is O(s) extra memory.

**9. How does undo remove the message from the receiver?**
Every message has a unique ID. The message is popped from the sender, then found by its
ID in the receiver's vector using sequential search, and erased.

**10. Could you search the received messages using binary search?**
By message ID, yes, because they are in order of ID. By sender ID, no, because they are
not sorted by sender. Sequential search is simpler and works for both.

**11. What happens if the undone message is in the receiver's favorites?**
It is removed from there too, using `removeFavorite`.

**12. How does the undo still work after restarting?**
The messages are saved from oldest to newest and pushed in the same order, so the latest
one is on the top again.

**13. Is undo really O(1)?**
`pop` is O(1). But the full operation also searches the receiver's messages, O(r), and
his favorites, O(f), and then saves the files.

**14. What does `const` after a function mean?**
The function does not change the object, for example `getSentList() const`.

**15. Why is `addContact(User &user, ...)` using `&`?**
Without it, the function would work on a copy of the user, and all the changes would
be lost.

**16. Is the sender really anonymous?**
Yes, inside the program. The receiver sees only the ID, and searching or viewing contacts
also shows IDs only. If they showed usernames, he could add the sender's ID to his
contacts and find out who he is. The one limit is the files: anyone who opens `users.txt`
can see the usernames, because the data is saved as plain text.

**17. What would you improve?**
Hide the passwords in the file, add to the end of the file when sending a message and
not write the whole file again, and let many users use the web page at the same time
(now it is one user at a time, like the console).

**18. Did you change the data structures to make the web page?**
No. The web page only replaces `cin` and `cout`. It calls the same `Saraha` and `User`
functions as the console, so the stack, queue, vectors, searches and sorting are the same.
