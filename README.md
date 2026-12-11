# ITT440 Group Project — TCP Client-Server String Reversal

A multi-language concurrent TCP client-server application built for **ITT440 (Network Programming)**. The server accepts a user-defined listening port, handles concurrent client connections, prints connected client details, reverses incoming strings (e.g., `"Hello ITT440"` $\rightarrow$ `"044TTI olleH"`), and returns the reversed text until the client disconnects.

---

## Language Combinations Supported

| Combination | Server | Client | Concurrency Technique |
| :--- | :--- | :--- | :--- |
| **1** | C (`server.c`) | C (`client.c`) | `fork()` multiprocessing |
| **2** | Python (`server.py`) | Python (`client.py`) | `threading` multithreading |
| **3** | C (`server.c`) | Java (`Client.java`) | `fork()` multiprocessing |
| **4** | Python (`server.py`) | Java (`Client.java`) | `threading` multithreading |

---

## Teammate Setup Guide (Ubuntu)

Follow these steps on your Ubuntu machine to clone the repository, set up Git, and push your changes.
PLEASEEEEEEEEEEEEEEEEEEEEEEEEE JANGAN PUSH COMPILE FILE DALAM REPO. KORANG RUN:

```bash
printf "client\nserver\n" > .gitignore
```
PASTU TANYA GEMINI TIME BILA NAK RUNNNNNNNNNNNNNNNNNNNNNN

### 1. Prerequisites
Make sure `git`, `gcc` are installed on Ubuntu:


### 2. Accept the Collaborator Invitation
Before you can push code to this repository:
1. Check your email or GitHub notifications for the collaborator invite to **`MuhaiminHaziq/ITT440_GroupProject`**.
2. Click **Accept invitation**.

### 3. Clone the Repository
Open your Ubuntu terminal, navigate to your workspace folder, and clone the repo:

```bash
git clone https://github.com/MuhaiminHaziq/ITT440_GroupProject.git
cd ITT440_GroupProject
```

*(Note: When you run `git clone`, Git automatically initializes the local `.git` repository and links `origin` to GitHub—you do **not** need to run `git init`.)*

### 4. Configure Your Git Identity
Set your name and GitHub email inside the cloned folder so your commits are properly credited:

```bash
git config user.name "Your GitHub Username"
git config user.email "your-github-email@example.com"
```

### 5. Save Your GitHub Credentials (Optional)
So you don't have to paste your GitHub Personal Access Token every time you push:

```bash
git config --global credential.helper store
```

---

## Daily Workflow (Pull, Code, Push)

Always pull the latest updates from teammates before starting work:

```bash
# 1. Get the latest changes from GitHub
git pull origin main

# 2. Add and commit your new or edited files
git add .
git commit -m "Describe what you added or updated"

# 3. Push your changes to GitHub
git push origin main
```

*(When prompted for **Password**, paste your GitHub **Personal Access Token** instead of your regular GitHub password.)*

---

## How to Compile & Run

### C Server & C Client
Open two terminals inside the project directory:

```bash
# Terminal 1 — Compile and start the C Server
gcc server.c -o server
./server

# Terminal 2 — Compile and start the C Client
gcc client.c -o client
./client
```

### Python Server & Python Client
```bash
# Terminal 1 — Start the Python Server
python3 server.py

# Terminal 2 — Start the Python Client
python3 client.py
```

### Java Client (Connects to either C Server or Python Server)
```bash
javac Client.java
java Client
```
