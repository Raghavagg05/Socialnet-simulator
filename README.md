# SocialNet Simulator

A command-line social network simulator using custom implementations of AVL Trees and Graphs for managing users, friendships, and posts.

## Files
- `main.cpp` - Main program with SocialNet class
- `graph.hpp` - Graph data structure for friendships
- `avl.hpp` - AVL Tree for posts storage
- `compile.sh` - Compilation script

## Compilation & Execution

```bash
chmod +x compile.sh
./compile.sh
./socialnet
```

Or manually:
```bash
g++ -std=c++17 -o socialnet main.cpp
./socialnet
```

The program reads commands from stdin.

## Commands

### User Management

**ADD_USER `<username>`**
- Adds a new user to the network
- Usernames are case-insensitive
```
ADD_USER Alice
Output: User Alice added.
```

### Friendship Operations

**ADD_FRIEND `<username1>` `<username2>`**
- Creates bidirectional friendship between users
```
ADD_FRIEND Alice Bob
Output: Friendship between Alice and Bob added.
```

**LIST_FRIENDS `<username>`**
- Lists user's friends in alphabetical order
```
LIST_FRIENDS Alice
Output: Bob
        Charlie
```

**DEGREES_OF_SEPARATION `<username1>` `<username2>`**
- Calculates shortest friendship path using BFS
- Returns 0 for same user, -1 if no path exists
```
DEGREES_OF_SEPARATION Alice David
Output: Degrees of separation: 3
```

**SUGGEST_FRIENDS `<username>` `<N>`**
- Recommends up to N "friends of friends"
- Ranked by mutual friends (descending), then alphabetically
- Returns nothing if N ≤ 0
```
SUGGEST_FRIENDS Alice 2
Output: Charlie (2 mutual friends)
        David (1 mutual friend)
```

### Post Management

**ADD_POST `<username>` `"<post content>"`**
- Adds a timestamped post for the user
- Content should be in double quotes
```
ADD_POST Alice "Hello world!"
Output: Post added by Alice.
```

**OUTPUT_POSTS `<username>` `<N>`**
- Shows N most recent posts in reverse chronological order
- Use N = -1 for all posts
```
OUTPUT_POSTS Alice 2
Output: "My latest post"
        "My second latest post"
```

## Error Handling

| Error | Output |
|-------|--------|
| Duplicate username | `Error: Username already exists.` |
| User not found | `Error: User not found.` |
| Invalid friendship | `Error: One or both users not found.` |
| Invalid post format | `Error: Invalid post format.` |
| Unknown command | `Error: Unknown command.` |
| No friend suggestions | `No suggestions found!` |

## Data Structures

- **Graph (Adjacency List)**: Represents user friendships, supports BFS for path finding
- **AVL Tree**: Stores posts sorted by timestamp for O(log n) insertion and efficient retrieval
- **HashMap**: Maps usernames to user IDs for O(1) lookup

## Example Session

```
ADD_USER Alice
ADD_USER Bob
ADD_FRIEND Alice Bob
ADD_POST Alice "Hello!"
LIST_FRIENDS Alice
OUTPUT_POSTS Alice -1
EXIT
```

**Output:**
```
User Alice added.
User Bob added.
Friendship between Alice and Bob added.
Post added by Alice.
Bob
"Hello!"
```

