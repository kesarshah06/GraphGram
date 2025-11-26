# GraphGram

GraphGram is a **C++17 social network simulator** that models users, friendships, posts, and friend recommendations using efficient data structures.
It integrates **graphs** for friendships and **AVL trees** for user post feeds, providing fast and scalable operations.

---

## How to Run

**Prerequisites:**
A C++17-compatible compiler (e.g., `g++`).

**Steps:**

```bash
# Make the run script executable (only once)
chmod +x run_sn.sh

# Compile and run the program
./run_sn.sh
```

The script automatically:

1. Compiles `main.cpp` with all dependencies.
2. Checks for errors.
3. Launches the interactive GraphGram terminal if compilation succeeds.

---

## Project Structure

```
GraphGram/
├── main.cpp           # Entry point & command shell
├── SocialNetwork.hpp  # Manager for users and the friendship graph
├── Graph.hpp          # Graph structure for friendships
├── User.hpp           # User class containing username and post feed
├── AVLTree.hpp        # Self-balancing AVL tree for posts
├── Helper.hpp         # Utility functions and command reference
├── run_sn.sh          # Script to compile and execute GraphGram
└── README.md          # Documentation
```

---

## Commands

| Command                  | Description                                        | Example                           |
| ------------------------ | -------------------------------------------------- | --------------------------------- |
| `ADD_USER <name>`        | Create a new user                                  | `ADD_USER alice`                  |
| `OPEN <name>`            | Log in as an existing user                         | `OPEN alice`                      |
| `CLOSE`                  | Log out the current user                           | `CLOSE`                           |
| `LIST_ALL`               | Show all registered users                          | `LIST_ALL`                        |
| `ADD_FRIEND <u1> <u2>`   | Create a friendship between two users              | `ADD_FRIEND alice bob`            |
| `LIST_FRIENDS [user]`    | Show all friends of a user                         | `LIST_FRIENDS alice`              |
| `MUTUALS <u1> <u2>`      | Show the number of mutual friends                  | `MUTUALS alice bob`               |
| `SEPARATION <u1> <u2>`   | Show degrees of separation between two users       | `SEPARATION alice bob`            |
| `SUGGEST [user] [n]`     | Suggest up to n potential friends based on mutuals | `SUGGEST alice 3`                 |
| `ADD_POST [user] <text>` | Create a new post                                  | `ADD_POST alice "Hello everyone"` |
| `OUT_POSTS [user] [n]`   | Display the n most recent posts                    | `OUT_POSTS alice 5`               |
| `TRENDING [n]`           | Show top n users with the most posts               | `TRENDING 3`                      |
| `PRINT`                  | Display the full friendship graph                  | `PRINT`                           |
| `HELP`                   | Display command reference                          | `HELP`                            |
| `EXIT`                   | Exit GraphGram                                     | `EXIT`                            |

---

## Features

* **Graph-based friendships** using adjacency lists (`unordered_map` with linked lists)
* **Friend recommendations** ranked by mutual friend count
* **Post feed** implemented as a self-balancing **AVL tree**
* **Trending users** ranked by post frequency
* **BFS-based degree of separation** between users
* **Case-insensitive command handling**
* **Session persistence** (commands like `OPEN`, `CLOSE`, `LIST_FRIENDS` respect login state)

---

## Example Session

```
> ADD_USER alice
> ADD_USER bob
> ADD_USER charlie
> ADD_FRIEND alice bob
> ADD_FRIEND bob charlie
> SUGGEST alice 3
> ADD_POST alice "Exploring GraphGram!"
> TRENDING 3
> OUT_POSTS alice 5
> EXIT
```

---

## Implementation Details

| Component         | Data Structure                 | Average Complexity          |
| ----------------- | ------------------------------ | --------------------------- |
| Friendship Graph  | `unordered_map<string, Node*>` | O(1) lookup, O(F) traversal |
| AVL Tree (Posts)  | Balanced BST                   | O(log N) insert/search      |
| Friend Suggestion | BFS-like traversal             | O(F²) per user              |
| Trending Users    | Min-heap (`priority_queue`)    | O(U log N)                  |

---

## Future Enhancements

* Persistent storage for users and posts
* Graph visualization and GUI support
* User engagement metrics
* JSON export/import for network data

---

