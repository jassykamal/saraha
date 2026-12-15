# Modified Saraha

An application for sending messages anonymously: the receiver sees only the ID of the
sender. The data is saved in text files. It has two versions that share the same code:
a **console** version and a **web page** version (the bonus GUI).

## Files

| File | What it has |
|---|---|
| `Message.h` | The `Message` struct |
| `User.h` / `User.cpp` | The `User` class: contacts, sent, received, favorites |
| `Saraha.h` / `Saraha.cpp` | The system: all users and the actions on them (no input or output) |
| `SarahaFiles.cpp` | The `Saraha` functions that save and load the files |
| `Input.h` / `Input.cpp` | Reading numbers and lines from the keyboard safely |
| `Console.cpp` | The console version: menus with `cin` / `cout` |
| `Web.cpp` | The web version: one function for each button of the page |
| `web/style.css` | The design of the web page |
| `httplib.h` | A one-file library that lets a C++ program answer a browser (not written by us) |
| `report.md` | The data structures, why they were chosen, and their complexity |
| `STUDY_GUIDE.md` | Explanation of the code and discussion questions |

## Run the console version with g++

Open a terminal in this folder:

```
g++ -std=c++20 -Wall -Wextra Console.cpp User.cpp Saraha.cpp SarahaFiles.cpp Input.cpp -o saraha
```

Then run `.\saraha` (PowerShell) or `./saraha` (Git Bash).

## Run the web version with g++

Open a terminal in this folder:

```
g++ -std=c++20 -static Web.cpp User.cpp Saraha.cpp SarahaFiles.cpp Input.cpp -o saraha_web -lws2_32
```

It takes about half a minute, because `httplib.h` is big. Then run `.\saraha_web`
(PowerShell) or `./saraha_web` (Git Bash), and open **http://localhost:8080** in the
browser. Keep the terminal open while using the page, and press **Ctrl + C** in it to
stop. Run it from this folder, so it finds `web/style.css`.

- `-static` puts the needed libraries inside the program, so it runs on any Windows PC.
- `-lws2_32` adds the Windows network library that `httplib.h` uses.

Both versions use the same data files, so a message sent on the web page can be seen in
the console version, and the opposite.

## Run with Visual Studio

1. Create a new project: **Console App** (C++). Delete the `.cpp` file it creates.
2. Copy `Console.cpp`, `User.cpp`, `Saraha.cpp`, `SarahaFiles.cpp`, `Input.cpp` and the
   `.h` files (except `httplib.h`) to the project folder.
3. In Solution Explorer, right-click the project, then **Add > Existing Item**, and
   choose these files.
4. Press **Ctrl + F5**.

## Data files

`users.txt`, `contacts.txt`, `messages.txt` and `favorites.txt` are created in the folder
the program is run from (in Visual Studio, this is the project folder). To start again
with no data, delete them.

## Sample run

The menus are not shown here, to keep it short.

```
Enter your choice: 1
Username: ahmed
Password: 123
Registered successfully. Your ID is 1 (use it to login).

Enter your choice: 1
Username: sara
Password: 456
Registered successfully. Your ID is 2 (use it to login).

Enter your choice: 2
ID: 1
Password: 123
Welcome ahmed!

Enter your choice: 1
ID of the user to add: 2
User ID 2 added to your contacts.

Enter your choice: 2
ID of the receiver: 2
Message: good luck in the exam
Message #1 sent.

Enter your choice: 2
ID of the receiver: 2
Message: sent by mistake
Message #2 sent.

Enter your choice: 3
Message #2 to user ID 2 was undone: sent by mistake

Enter your choice: 4
ID of the contact: 50
NOT FOUND

Enter your choice: 13
Logged out.

Enter your choice: 2
ID: 2
Password: 456
Welcome sara!

Enter your choice: 1
ID of the user to add: 1
User ID 1 added to your contacts.

Enter your choice: 7
ID of the contact (0 = all senders): 1
Message #1 from user ID 1: good luck in the exam
```

## How to contribute

You need [Git](https://git-scm.com/downloads) and a GitHub account. First, accept the
invitation to the repository (GitHub sends it by email).

**1. Clone the repository** (only the first time). This downloads the project:

```
git clone https://github.com/jassykamal/saraha.git
cd saraha
```

**2. Get the latest version and make a branch.** A branch is your own copy to work on,
so `main` always has working code. Give it a name that describes your change:

```
git switch main
git pull
git switch -c my-change
```

**3. Edit the code**, then compile and test it (see "Run with g++" above).

**4. Commit.** This saves your changes on your computer, with a short message:

```
git add .
git commit -m "Describe what you changed"
```

**5. Push.** This uploads your branch to GitHub:

```
git push -u origin my-change
```

**6. Open a pull request.** Open the repository on GitHub, click
**Compare & pull request**, write what you changed, and click **Create pull request**.
After someone reviews it, click **Merge pull request** to add it to `main`.

For the next change, start again from step 2 with a new branch name.
