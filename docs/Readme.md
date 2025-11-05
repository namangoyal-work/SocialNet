# SocialNet Simulator

A command-line social network simulator implementing user management, friendships, and content posting using AVL Trees and Graphs.

## Table of Contents
- [Project Overview](#project-overview)
- [Command Reference](#command-reference)
- [Data Structures & Implementation](#data-structures--implementation)
- [Architecture & Design](#architecture--design)
- [Technical Documentation](#technical-documentation)
- [Installation](#installation)
- [Usage](#usage)
- [Time Complexity Analysis](#time-complexity-analysis)

---

## Project Overview

SocialNet simulates a basic social network backend with the following features:
- **User management** (add users)
- **Friendship connections** (bidirectional)
- **Friend recommendations** (friends of friends)
- **Shortest path calculation** (degrees of separation)
- **Post creation and retrieval** (sorted by timestamp)

---

## Command Reference

**Note:** Since SocialNet is a CLI program, all commands are **case-insensitive**. For example, `ADD_USER` is treated equivalently to `aDd_USer` or `add_user`.

### Keys
- `<parameter>` implies a **mandatory parameter** that must be provided by the user
- **No error handling** is done for missing mandatory parameters (may cause unexpected behavior)
- All parameters (usernames, post content) are **case-insensitive**
  - Example: `"Naman Goyal"` ≡ `"NAMAN GOYAL"` ≡ `"NaMan GOYal"`
- Quotes are only shown to distinguish parameter values from text (not required unless explicitly mentioned)

---

### User Management Commands

#### `ADD_USER <username>`
Adds a new user to the network, initially with no friends and no posts.

**Error Handling:**
- If username already exists: Displays error message indicating username is taken
- Usernames can be arbitrarily long strings (up to C++ string capacity)
- Any character sequence that C++ can encode in strings is allowed

**Example:**
```
ADD_USER alice
ADD_USER bob
```

---

#### `ADD_FRIEND <username1> <username2>`
Establishes a bidirectional friendship between two existing users.

**Error Handling:**
- If either username doesn't exist: Displays relevant error message
- If friendship already exists: Indicates with error message
- If `username1` equals `username2`: No friendship established (error message shown)

**Example:**
```
ADD_FRIEND alice bob
```

---

#### `LIST_FRIENDS <username>`
Prints an alphabetically sorted list of the specified user's friends.
- Each username is printed on a new line
- Order: Alphabetically ascending

**Error Handling:**
- If username doesn't exist: Displays error message
- If user has no friends: Displays appropriate message

**Example:**
```
LIST_FRIENDS alice
```
**Output:**
```
bob
charlie
eve
```

---

### Friend Recommendation Commands

#### `SUGGEST_FRIENDS <username> <N>`
Recommends up to N new friends who are "friends of friends" but not already friends.

**Ranking Algorithm:**
1. **Primary:** Number of mutual friends (descending)
2. **Tiebreaker:** Alphabetical order of usernames

**Edge Cases:**
- If `N ≤ 0`: Output nothing
- If fewer than N candidates exist: List all available
- Candidates must not already be friends

**Error Handling:**
- If username doesn't exist: Displays error message
- If no recommendations available: Displays appropriate message

**Example:**
```
SUGGEST_FRIENDS alice 3
```
**Output:**
```
david
frank
george
```

---

#### `DEGREES_OF_SEPARATION <username1> <username2>`
Calculates the length of the shortest friendship path between two users.
- Returns path length if path exists
- Returns `-1` if no path exists

**Error Handling:**
- If either username doesn't exist: Displays error message
- If `username1` equals `username2`: Returns `0`

**Example:**
```
DEGREES_OF_SEPARATION alice charlie
```
**Output:**
```
Degrees of separation between alice and charlie: 2
```

---

### User Content Operations

#### `ADD_POST <username> <post_content>`
Adds a post with specified content to the user's posts.

**Important Notes:**
- As specified by TA: **No quotes required** for `<post_content>` parameter
- Multiple posts with identical content are allowed

**Error Handling:**
- If username doesn't exist: Displays error message

**Example:**
```
ADD_POST alice Hello everyone! This is my first post.
```

---

#### `OUTPUT_POSTS <username> <N>`
Outputs the most recent N posts of the user in reverse chronological order (newest first).

**Special Cases:**
- If `N = -1`: Output **all** posts
- If user has fewer than N posts: Output all available posts
- If `N ≤ -1`: Output all posts
- If `N = 0`: Display error message (only non-zero values allowed)

**Error Handling:**
- If username doesn't exist: Displays error message

**Example:**
```
OUTPUT_POSTS alice 3
```
**Output:**
```
Posts by alice:
Just finished my data structures assignment.
Having a great day today!
Hello everyone! This is my first post.
```

---

## Data Structures & Implementation

### 1. AVL Tree (Self-Balancing Binary Search Tree)

**Purpose:** Store each user's posts sorted by timestamp for efficient retrieval

**File:** `AvlTree.hpp`, `AvlTree.cpp`, `AvlNode.hpp`, `AvlNode.cpp`

**Why AVL Tree?**
- Maintains O(log n) height guarantee through self-balancing
- Efficient insertion: O(log n)
- Efficient retrieval of N most recent posts: O(log n + N)
- Better than regular BST (which can degrade to O(n) in worst case)

**Implementation Details:**

**AvlNode Structure:**
```cpp
class AvlNode {
private:
    Post m_post;           // Post data (content + timestamp)
    int m_height;          // Height of node for balancing
    AvlNode* m_left;       // Left child pointer
    AvlNode* m_right;      // Right child pointer
};
```

**Key Functions:**

- **`insert(Post)`**: Inserts post and rebalances tree
  - Uses recursive insertion
  - Updates heights after insertion
  - Calls `balance()` to maintain AVL property

- **`balance(AvlNode* node)`**: Maintains AVL tree balance
  - Calculates balance factor: `height(left) - height(right)`
  - If balance factor > 1 (left-heavy):
    - Left-Right case: Rotate left on child, then rotate right
    - Left-Left case: Single right rotation
  - If balance factor < -1 (right-heavy):
    - Right-Left case: Rotate right on child, then rotate left
    - Right-Right case: Single left rotation

- **Rotation Functions:**
  - `rotateLeft(AvlNode*)`: Performs left rotation
  - `rotateRight(AvlNode*)`: Performs right rotation
  - Both update heights after rotation

- **`getRecentPosts(int n)`**: Retrieves N most recent posts
  - Uses **reverse inorder traversal** (right → root → left)
  - This gives posts in descending timestamp order (newest first)
  - Stops after N posts collected

**Four Rotation Cases:**

1. **Left-Left (LL):**
   ```
       z                  y
      / \                / \
     y   T4     →       x   z
    / \                    / \
   x   T3                 T3  T4
   ```
   Solution: Single right rotation at z

2. **Right-Right (RR):**
   ```
   z                      y
    \                    / \
     y          →       z   x
      \                  \
       x                  T2
   ```
   Solution: Single left rotation at z

3. **Left-Right (LR):**
   ```
     z                  z                x
    / \                / \              / \
   y   T4    →        x   T4    →      y   z
    \                /
     x              y
   ```
   Solution: Left rotation at y, then right rotation at z

4. **Right-Left (RL):**
   ```
   z                  z                x
    \                  \              / \
     y        →         x      →     z   y
    /                    \
   x                      y
   ```
   Solution: Right rotation at y, then left rotation at z

---

### 2. Graph (Adjacency List Representation)

**Purpose:** Represent the social network where users are vertices and friendships are edges

**File:** `Graph.hpp`, `Graph.cpp`

**Why Adjacency List?**
- Space efficient: O(V + E) where V = users, E = friendships
- Fast friendship checks: O(1) average case using `unordered_set`
- Efficient for BFS traversal (degrees of separation)
- Better than adjacency matrix for sparse graphs (most social networks are sparse)

**Implementation Details:**

**Data Members:**
```cpp
class Graph {
private:
    // Username (lowercase) → User object pointer
    std::unordered_map<std::string, User*> m_users;
    
    // Username → Set of friend usernames
    std::unordered_map<std::string, std::unordered_set<std::string>> m_adjacencyList;
};
```

**Key Functions:**

- **`addUser(string username)`**: O(1)
  - Converts username to lowercase (case-insensitive)
  - Creates new User object
  - Adds to `m_users` HashMap
  - Initializes empty friend set in `m_adjacencyList`

- **`addFriendship(string u1, string u2)`**: O(1) average
  - Validates both users exist
  - Prevents self-friendship
  - Adds bidirectional edge:
    - `m_adjacencyList[u1].insert(u2)`
    - `m_adjacencyList[u2].insert(u1)`

- **`getFriends(string username)`**: O(F log F)
  - Retrieves friend set from adjacency list
  - Converts to vector
  - Sorts alphabetically using `std::sort`
  - Returns sorted vector

- **`degreesOfSeparation(string u1, string u2)`**: O(V + E)
  - Implements **Breadth-First Search (BFS)**
  - Uses queue for level-order traversal
  - Uses HashMap to track distances
  - Algorithm:
    ```
    1. Initialize queue with u1, set distance[u1] = 0
    2. While queue not empty:
       a. Dequeue current user
       b. For each friend of current:
          - If not visited:
            * Set distance[friend] = distance[current] + 1
            * If friend == u2, return distance
            * Enqueue friend
    3. If u2 never found, return -1
    ```

- **`suggestFriends(string username, int n)`**: O(F²)
  - Algorithm:
    ```
    1. Get all friends of user (F friends)
    2. For each friend:
       a. For each friend-of-friend (FOF):
          - If FOF is not user and not already friend:
            * Increment mutual friend count for FOF
    3. Sort candidates by:
       a. Mutual friend count (descending)
       b. Alphabetically (ascending) for ties
    4. Return top N candidates
    ```
  - Uses `std::map` to count mutual friends
  - Uses custom comparator for sorting:
    ```cpp
    [](pair<string,int> a, pair<string,int> b) {
        if (a.second != b.second)
            return a.second > b.second;  // More mutual friends first
        return a.first < b.first;        // Alphabetical for ties
    }
    ```

---

### 3. HashMap (Unordered Map)

**Purpose:** O(1) average case user lookup by username

**Why HashMap?**
- Fast lookup: O(1) average, O(n) worst case
- Stores username → User object mapping
- Better than array/vector (would require O(n) search)
- Better than BST (would be O(log n) lookup)

**Implementation:**
- Uses C++ STL `std::unordered_map<std::string, User*>`
- Key: Username (lowercase string)
- Value: Pointer to User object
- Hash function: Default std::hash for strings

---

### 4. Post Class

**Purpose:** Encapsulate post content and timestamp

**File:** `Post.hpp`, `Post.cpp`

**Data Members:**
```cpp
class Post {
private:
    std::string m_content;    // Post text content
    long long m_timestamp;    // Unix timestamp (for ordering)
};
```

**Why Separate Post Class?**
- Encapsulation: Groups related data
- Comparison operators: Overloaded for AVL tree ordering
- Single Responsibility Principle: Post manages its own data

**Comparison Operators:**
```cpp
bool operator<(const Post& other) const {
    return m_timestamp < other.m_timestamp;
}

bool operator>(const Post& other) const {
    return m_timestamp > other.m_timestamp;
}
```
These enable AVL tree to order posts by timestamp.

---

### 5. User Class

**Purpose:** Represent a user with username and posts

**File:** `User.hpp`, `User.cpp`

**Data Members:**
```cpp
class User {
private:
    std::string m_username;    // Lowercase username
    AvlTree* m_posts;          // Pointer to AVL tree of posts
};
```

**Why User Owns AVL Tree?**
- Encapsulation: Each user manages their own posts
- Memory management: User destructor deletes AVL tree
- Separation of concerns: User handles posts, Graph handles friendships

**Key Functions:**
- **`addPost(content, timestamp)`**: Inserts post into AVL tree
- **`getRecentPosts(n)`**: Delegates to AVL tree's `getRecentPosts()`

---

### 6. SocialNetwork Class (Facade)

**Purpose:** High-level interface coordinating Graph and User operations

**File:** `SocialNetwork.hpp`, `SocialNetwork.cpp`

**Data Members:**
```cpp
class SocialNetwork {
private:
    Graph* m_graph;            // Pointer to social network graph
    long long m_postCounter;   // Auto-incrementing timestamp
};
```

**Why Facade Pattern?**
- Simplifies interface: CommandParser only needs to call SocialNetwork
- Encapsulates complexity: Hides Graph and AVL tree details
- Manages global state: Post counter for timestamps
- Single point of control: All operations go through one interface

**Key Functions:**
- Wraps Graph operations: `addUser()`, `addFriend()`, etc.
- Adds business logic: Error messages, validation
- Manages post timestamps: Uses `m_postCounter++` for ordering

---

### 7. CommandParser Class

**Purpose:** Parse stdin commands and execute corresponding operations

**File:** `CommandParser.hpp`, `CommandParser.cpp`

**Implementation:**
```cpp
void CommandParser::parseCommand(const string& line) {
    istringstream iss(line);
    string command;
    iss >> command;
    
    // Convert to uppercase for case-insensitive matching
    transform(command.begin(), command.end(), command.begin(), 
              [](char c) { return toupper(c); });
    
    if (command == "ADD_USER") {
        // Extract username and call network->addUser()
    }
    // ... handle other commands
}
```

**Why Separate Parser?**
- Separation of concerns: Parsing logic separate from business logic
- Single Responsibility Principle: Only handles I/O
- Easy to modify: Can change command format without touching core logic

---

### 8. Utils Namespace

**Purpose:** Helper functions for string manipulation

**File:** `Utils.hpp`, `Utils.cpp`

**Functions:**
- **`toLowerCase(string)`**: Converts string to lowercase for case-insensitive matching
- **`getCurrentTimestamp()`**: Gets current Unix timestamp
- **`trim(string)`**: Removes leading/trailing whitespace

**Why Utils?**
- DRY principle: Avoid duplicating string operations
- Reusability: Used by multiple classes
- Maintainability: Change once, affects everywhere

---

## Architecture & Design

### Design Patterns Used

1. **Facade Pattern** (SocialNetwork)
   - Simplifies complex subsystems (Graph, AVL Trees)
   - Provides unified interface

2. **Encapsulation** (Throughout)
   - Private members with public interfaces
   - `m_` prefix for member variables

3. **Single Responsibility Principle** (All classes)
   - Post: Manages post data
   - AvlTree: Manages tree operations
   - Graph: Manages network topology
   - User: Manages user data
   - SocialNetwork: Coordinates operations
   - CommandParser: Handles I/O

4. **Dependency Inversion** 
   - SocialNetwork depends on Graph abstraction
   - CommandParser depends on SocialNetwork interface

### Memory Management

**Dynamic Allocation:**
- `Graph` owns all `User*` pointers
- `User` owns its `AvlTree*` pointer
- `AvlTree` owns all `AvlNode*` pointers

**Deallocation:**
- `Graph` destructor: Deletes all users
- `User` destructor: Deletes AVL tree
- `AvlTree` destructor: Recursively deletes all nodes

**No Memory Leaks:**
- All `new` has corresponding `delete`
- Proper destructor chain ensures cleanup

---

## Technical Documentation

### File Organization

```
SocialNetSimulator/
├── include/                    # All header files
│   ├── Post.hpp               # Post class declaration
│   ├── AvlNode.hpp            # AVL node declaration
│   ├── AvlTree.hpp            # AVL tree declaration
│   ├── User.hpp               # User class declaration
│   ├── Utils.hpp              # Utility functions
│   ├── Graph.hpp              # Graph class declaration
│   ├── SocialNetwork.hpp      # Facade class declaration
│   └── CommandParser.hpp      # Parser declaration
├── src/                       # All source files
│   ├── Post.cpp               # Post implementation
│   ├── AvlNode.cpp            # AVL node implementation
│   ├── AvlTree.cpp            # AVL tree with balancing
│   ├── User.cpp               # User implementation
│   ├── Utils.cpp              # Utility implementations
│   ├── Graph.cpp              # Graph with BFS
│   ├── SocialNetwork.cpp      # Facade implementation
│   ├── CommandParser.cpp      # Parser implementation
│   └── main.cpp               # Entry point
├── build/                     # Build artifacts (generated)
├── bin/                       # Executables (generated)
├── Makefile                   # Build automation
└── README.md                  # This file
```

### Header Include Chain

```
main.cpp
  ↓ includes
SocialNetwork.hpp
  ↓ includes
Graph.hpp
  ↓ includes
User.hpp
  ↓ includes
AvlTree.hpp
  ↓ includes
AvlNode.hpp
  ↓ includes
Post.hpp
```

This ensures proper dependency resolution and avoids circular includes.

### Const-Correctness

All getter methods are marked `const`:
```cpp
std::string User::getUsername() const { return m_username; }
int AvlTree::getSize() const { return m_size; }
```

This guarantees they don't modify object state.

---

## Installation

### Requirements
- **C++17** or later
- **Compiler:** 
  - Linux: g++ (GCC 7.0+)
  - macOS: clang++
- **Make** build system

### Compilation

**Linux/Ubuntu:**
```bash
make clean
make
```

**macOS:**
```bash
# Use macOS-specific compiler flags
clang++ -std=c++17 -fPIC -Iinclude -c src/*.cpp
clang++ *.o -o bin/socialnet
```

**Manual Compilation:**
```bash
mkdir -p build bin

# Compile each file
g++ -std=c++17 -Wall -Wextra -Iinclude -c src/Post.cpp -o build/Post.o
g++ -std=c++17 -Wall -Wextra -Iinclude -c src/AvlNode.cpp -o build/AvlNode.o
# ... (repeat for all .cpp files)

# Link
g++ build/*.o -o bin/socialnet
```

---

## Usage

### Running the Program

**Interactive Mode:**
```bash
./bin/socialnet
```

**Batch Mode (from file):**
```bash
./bin/socialnet < input.txt
```

### Example Session

```bash
$ ./bin/socialnet
=========================================
   SocialNet Simulator - COL106
=========================================
Enter commands (type EXIT to quit):

ADD_USER alice
User alice added successfully.

ADD_USER bob
User bob added successfully.

ADD_FRIEND alice bob
Friendship between alice and bob added successfully.

LIST_FRIENDS alice
Friends of alice:
bob

ADD_POST alice Hello world!
Post added for alice.

OUTPUT_POSTS alice -1
Posts by alice:
Hello world!

EXIT
Exiting...
```

---

## Time Complexity Analysis

| Operation | Time Complexity | Space | Explanation |
|-----------|----------------|-------|-------------|
| **ADD_USER** | O(1) | O(1) | HashMap insertion |
| **ADD_FRIEND** | O(1) | O(1) | Set insertion (amortized) |
| **LIST_FRIENDS** | O(F log F) | O(F) | F friends, sorting required |
| **SUGGEST_FRIENDS** | O(F²) | O(F²) | Iterate friends of friends |
| **DEGREES_OF_SEPARATION** | O(V + E) | O(V) | BFS traversal of graph |
| **ADD_POST** | O(log P) | O(1) | AVL tree insertion |
| **OUTPUT_POSTS** | O(log P + N) | O(N) | Tree traversal + output |

**Legend:**
- V = Number of users (vertices)
- E = Number of friendships (edges)
- F = Number of friends for a user
- P = Number of posts for a user
- N = Number of posts to retrieve

### Space Complexity

- **Graph Storage:** O(V + E) for adjacency list
- **All AVL Trees:** O(P_total) where P_total = sum of all posts
- **User HashMap:** O(V) for user lookup

**Total Space:** O(V + E + P_total)

---
