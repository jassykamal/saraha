# Modified Saraha - Project Report

Data Structures and Algorithms course project (C++ console application).

Modified Saraha lets users send messages anonymously: the receiver sees only the
**ID** of the sender, never his username. All the data is saved in text files.

## 1. Requirements and data structures

In the table: **n** = number of users, **c** = contacts of one user,
**s** = sent messages of one user, **r** = received messages of one user,
**f** = favorites of one user.

| # | Requirement | Data structure | Why it fits | Time complexity |
|---|---|---|---|---|
| 1 | Register / login | `map<int, User>` (key = user ID) | The map is a balanced binary search tree, so a user is found by ID quickly without checking all the users | Login: O(log n). Register: O(n), because the username must be unique and the map is not ordered by username |
| 2 | Add a contact | `vector<int>` kept **sorted** | The new ID is put in its correct place (one step of insertion sort), so the vector is always ready for binary search | O(log c) to check for a duplicate + O(c) to shift = **O(c)** |
| 3 | Send a message to a contact | sender: `stack<Message>`, receiver: `vector<Message>` | The new message is always added at the end (top of the stack, back of the vector) | O(log c) to check the contact + O(log n) to find the receiver + O(1) for each push |
| 4 | Undo the last sent message | `stack<Message>` | The last message sent is the first one to undo: LIFO | `pop` is **O(1)**. Removing it from the receiver is O(r + f) |
| 5 | Search for a contact | sorted `vector<int>` + **binary search** | Each comparison cuts the searched range in half | **O(log c)** |
| 6 | View the contacts of a user | `map` + `vector<int>` | Find the user in the map, then walk through his vector | O(log n) to find the user + O(c) to print his contacts |
| 7 | View sent messages from latest to oldest | copy of the `stack` | Popping a stack gives the latest first, which is exactly the required order | O(s) |
| 8 | View received messages from a contact | `vector<Message>` + **sequential search** | The messages are ordered by arrival and not by sender, and we want all the matches, so every message must be checked | O(r) |
| 9 | Put a message in favorites | `queue<Message>` | The new favorite enters at the rear | `push` is **O(1)**. Finding the message is O(r), checking it is not already a favorite is O(f) |
| 10 | Remove the oldest favorite | `queue<Message>` | The oldest favorite is always at the front: FIFO | **O(1)** |
| 11 | View all favorites | copy of the `queue` | A queue has no iterators, so we pop a copy (Lecture 8) | O(f) |

**Files:** after every change the related file is written again, so saving is
linear in the size of that file. For the messages it is O(M log M), where M is
the number of all messages, because they are put in a `map` to order them by ID.
This is the price of the rule "nothing is lost if the program is closed".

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

**Why a map for the users, and not a vector?**
Finding a user by ID is done in login, sending, undo, and viewing contacts.
In a map it is O(log n). In an unsorted vector it would be O(n).

**Why a map, and not the simple BST of Lecture 9?**
Our IDs are 1, 2, 3, 4, ... If we insert them in this order in a simple BST, every
new node goes to the right, so the tree becomes like a linked list and searching
becomes O(n). The map balances itself, so it stays O(log n).

**Why a vector for the received messages?**
We need to look at all of them (to filter by sender), and to remove one from any
position when its sender undoes it. A stack or a queue allows neither directly.

## 3. Class diagram

```mermaid
classDiagram
    class Saraha {
        -map~int, User~ users
        -int nextUserID
        -int nextMessageID
        +run()
        -registerUser()
        -login()
        -userMenu(user)
        -addContact(user)
        -sendMessage(user)
        -undoMessage(user)
        -searchContact(user)
        -viewContacts(user)
        -viewReceived(user)
        -addToFavorites(user)
        -removeFromFavorites(user)
        -loadData()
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
        +addSent(m)
        +undoLastSent() Message
        +viewSent()
        +addReceived(m)
        +removeReceived(messageID)
        +viewReceivedFrom(senderID)
        +addFavorite(messageID)
        +removeOldestFavorite() Message
        +viewFavorites()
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
- **The receiver can enter 0 to view the messages of all senders.** Without this, he
  would not know which IDs sent him messages. He can also view messages from a
  sender who is not in his own contacts.
- **Contacts are shown by ID only, without usernames.** If searching or viewing contacts
  showed usernames, a receiver could add the sender's ID to his contacts and find out
  who he is. Now the program never shows a user the username that belongs to another ID.
- **Passwords are saved as plain text.** This is simple and enough for a course
  project, but a real application must not do it.
