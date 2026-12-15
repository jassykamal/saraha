# Modified Saraha - Project Report

Data Structures and Algorithms course project (C++, console and web page versions).

Modified Saraha lets users send messages anonymously: the receiver sees only the
**ID** of the sender, never his username. All the data is saved in text files.

## 1. Requirements and data structures

In the table: **n** = number of users, **c** = contacts of one user,
**s** = sent messages of one user, **r** = received messages of one user,
**f** = favorites of one user.

| # | Requirement | Data structure | Why it fits | Time complexity |
|---|---|---|---|---|
| 1 | Register / login | `vector<User>` (user ID x is at index x - 1) | IDs are 1, 2, 3, ... with no gaps, so the ID tells us the index directly | Login: **O(1)**. Register: O(n), because the username must be unique (sequential search) |
| 2 | Add a contact | `vector<int>` kept **sorted** | The new ID is put in its correct place (one step of insertion sort), so the vector is always ready for binary search | O(log c) to check for a duplicate + O(c) to shift = **O(c)** |
| 3 | Send a message to a contact | sender: `stack<Message>`, receiver: `vector<Message>` | The new message is always added at the end (top of the stack, back of the vector) | O(log c) to check the contact + O(1) to find the receiver + O(1) for each push |
| 4 | Undo the last sent message | `stack<Message>` | The last message sent is the first one to undo: LIFO | `pop` is **O(1)**. Removing it from the receiver is O(r + f) |
| 5 | Search for a contact | sorted `vector<int>` + **binary search** | Each comparison cuts the searched range in half | **O(log c)** |
| 6 | View the contacts of a user | `vector<User>` + `vector<int>` | Find the user by index, then walk through his vector | O(1) to find the user + O(c) to print his contacts |
| 7 | View sent messages from latest to oldest | copy of the `stack` | Popping a stack gives the latest first, which is exactly the required order | O(s) |
| 8 | View received messages from a contact | binary search on the contacts, then `vector<Message>` + **sequential search** | First we check the ID is a contact. The messages are ordered by arrival and not by sender, and we want all the matches, so every message must be checked | O(log c + r) |
| 9 | Put a message in favorites | `queue<Message>` | The new favorite enters at the rear | `push` is **O(1)**. Finding the message is O(r), checking it is not already a favorite is O(f) |
| 10 | Remove the oldest favorite | `queue<Message>` | The oldest favorite is always at the front: FIFO | **O(1)** |
| 11 | View all favorites | copy of the `queue` | A queue has no iterators, so we pop a copy (Lecture 8) | O(f) |

**Files:** after every change the related file is written again, so saving is
linear in the size of that file. For the messages, they are collected from all the
users and sorted by ID with **insertion sort**. This is O(M²) in the worst case, where M
is the number of all messages, but it is fast when the data is almost sorted, as here
(each user's messages are already in order). This is the price of the rule "nothing is
lost if the program is closed".

**Extra features:** delete a contact (binary search + `erase`, O(c)), change the
password (O(n) to save the file), and the number of received messages shown in the
menu (`size()`, O(1)).

## 2. Why not another data structure?

**Why a stack for the sent messages, and not a vector?**
A vector with `push_back` and `pop_back` would have the same speed. But undo only
needs the last message, and a stack allows only that. As Lecture 7 says, using a
restricted list is more natural and prevents errors: nobody can remove a message
from the middle by mistake.

**Why a queue for the favorites, and not a vector or a stack?**
We remove the **oldest** favorite, which is the first one added (FIFO). A stack
would remove the newest one. A vector would have to shift all the elements after
removing the first one, which is O(f), but the queue does it in O(1).

**Why binary search on the contacts, and not sequential search?**
Contacts are searched often: in "search for a contact", before adding a contact,
and before sending every message. For 1000 contacts, sequential search may need
1000 comparisons, and binary search needs about 10. The cost is that adding a
contact must keep the vector sorted (O(c)), but adding is done less often.

**Why a vector for the contacts, and not a list?**
Binary search needs `contacts[mid]` directly. This is O(1) in a vector, but a
list must walk from the beginning to reach the middle, so the binary search would
not be O(log c) anymore.

**Why a vector for the users, and not a map or a BST?**
Finding a user by ID is done in login, sending, undo, and viewing contacts.
Our IDs are given as 1, 2, 3, ... and users are never deleted, so user x is always at
index x - 1. Finding a user is then **O(1)**, which is faster than any search.
A simple BST (Lecture 9) would be worse here: inserting 1, 2, 3, ... in order makes
every new node go to the right, so the tree becomes like a linked list and searching
becomes O(n).

**Why insertion sort for saving the messages?**
The messages of each user are already in order, so the collected vector is almost
sorted. Insertion sort is very fast on almost sorted data (close to O(M)), while
selection sort always does O(M²) comparisons.

**Why a vector for the received messages?**
We need to look at all of them (to filter by sender), and to remove one from any
position when its sender undoes it. A stack or a queue allows neither directly.

## 3. Class diagram

```mermaid
classDiagram
    class Saraha {
        -vector~User~ users
        -int nextMessageID
        +userExists(id) bool
        +getUser(id) User
        +registerUser(username, password) string
        +login(id, password) bool
        +addContact(user, contactID) string
        +deleteContact(user, contactID) string
        +searchContact(user, contactID) string
        +sendMessage(user, receiverID, text) string
        +undoMessage(user) string
        +addToFavorites(user, messageID) string
        +removeFromFavorites(user) string
        +changePassword(user, old, new) string
        -loadUsers()
        -saveUsers()
        -saveContacts()
        -saveMessages()
        -saveFavorites()
    }
    class User {
        -int id
        -string username
        -string password
        -vector~int~ contacts
        -stack~Message~ sent
        -vector~Message~ received
        -queue~Message~ favorites
        +searchContact(contactID) int
        +addContact(contactID)
        +removeContact(contactID)
        +addSent(m)
        +undoLastSent() Message
        +getSentList() vector
        +addReceived(m)
        +removeReceived(messageID)
        +getReceivedFrom(senderID) vector
        +addFavorite(messageID)
        +removeOldestFavorite() Message
        +getFavoritesList() vector
    }
    class Message {
        +int messageID
        +int senderID
        +int receiverID
        +string text
    }
    Saraha "1" *-- "many" User : users
    User "1" *-- "many" Message : sent, received, favorites
```

(The diagram shows the main functions only.)

## 4. Files

| File | One line is | Order |
|---|---|---|
| `users.txt` | `id\|username\|password` | by ID |
| `contacts.txt` | `userID contactID` | by user ID |
| `messages.txt` | `messageID\|senderID\|receiverID\|text` | oldest to newest |
| `favorites.txt` | `userID messageID` | oldest favorite to newest, for each user |

The order matters. Messages are loaded from oldest to newest, so the latest one is
pushed last and is on the **top** of the stack again, and undo still works after a
restart. Favorites are pushed in the same order they left the queue, so the oldest
one is at the **front** again.

The text is the last part of its line, so a message can contain spaces and even `|`.
A username can't contain `|`.

## 5. Design decisions and limits

- **Undo also removes the message from the receiver's favorites.** Otherwise the
  receiver could still read a message that was undone.
- **Viewing received messages from a contact checks that the ID is in the contacts**,
  as the requirement says, and prints NOT FOUND if not. The receiver can also enter
  0 to view the messages of all senders; without this, he would not know which IDs
  sent him messages (so he could add them as contacts).
- **Contacts are shown by ID only, without usernames.** If searching or viewing contacts
  showed usernames, a receiver could add the sender's ID to his contacts and find out
  who he is. Now the program never shows a user the username that belongs to another ID.
- **Passwords are saved as plain text.** This is simple and enough for a course
  project, but a real application must not do it.
- **After a restart, the ID of an undone message can be given again.** The next
  message ID is the largest ID in the file + 1. If the last message was undone, its ID
  is not in the file anymore. This is harmless, because the undone message was deleted
  everywhere, so two messages never have the same ID at the same time.
- **Deleting a contact keeps the old messages.** Only the contact is removed.
