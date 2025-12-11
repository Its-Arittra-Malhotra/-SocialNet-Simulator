# Social Network Simulation

## Overview

This program simulates a simple **social network system** where users can:
- Add friends
- Create posts (stored in an **AVL tree** for efficient ordering)
- View recent posts
- Be suggested friends based on **mutual connections**
- Find degrees of separation between two users

It uses:
- **AVL Trees** → To store posts chronologically.  
- **Graph (Adjacency List)** → To store friendships.  
- **BFS** → To compute degrees of separation.

---


## Detailed Command Reference

This section describes **each command**, including:
- Input format
- Valid and invalid cases
- Example outputs

---

### 1. `ADD_USER <username>`

#### **Valid Input**
- `<username>` is a single word (letters/numbers only, no spaces).  
- Case-insensitive (stored in lowercase).  
- Example:
  ```
  ADD_USER Alice
  ```

#### **Valid Output**
```
User added successfully
```

#### **Invalid Cases**
| Case | Example | Output |
|------|----------|--------|
| No username provided | `ADD_USER` | *(No username read; ignored silently)* |
| Username already exists | `ADD_USER Alice` (after first time) | `User already exists` |
| Username with space | `ADD_USER John Doe` | Adds user `john`, ignores `Doe` silently |

---

### 2. `ADD_FRIEND <user1> <user2>`

#### **Valid Input**
- Both users must already exist.
- Usernames are case-insensitive.  
- Example:
  ```
  ADD_FRIEND Alice Bob
  ```

#### **Valid Output**
```
Friendship success between alice and bob
```

#### **Invalid Cases**
| Case | Example | Output |
|------|----------|--------|
| One or both users don't exist | `ADD_FRIEND Alice Tom` | `INVALID INPUT : either one or both the users are non-existent` |
| Same user added as friend | `ADD_FRIEND Alice Alice` | Still prints success (self-friendship not explicitly blocked) |

---

### 3. `ADD_POST <username> <content>`

#### **Valid Input**
- `<username>` must already exist.  
- `<content>` can include spaces — everything after username is post content.  
- Example:
  ```
  ADD_POST Alice Hello everyone!
  ```

#### **Valid Output**
```
posted successfully
```

#### **Invalid Cases**
| Case | Example | Output |
|------|----------|--------|
| Non-existent user | `ADD_POST Tom Hello` | `User does not exist` |
| Missing content | `ADD_POST Alice` | Adds an empty post (still accepted) |
| Extra leading spaces | `ADD_POST Alice    Hi!` | Leading spaces kept in post content |

---

### 4. `LIST_FRIENDS <username>`

#### **Valid Input**
- `<username>` must already exist.  
- Example:
  ```
  LIST_FRIENDS Alice
  ```

#### **Valid Output**
If friends exist:
```
bob
charlie
```
If no friends:
```
User has no friends :(
```

#### **Invalid Cases**
| Case | Example | Output |
|------|----------|--------|
| User does not exist | `LIST_FRIENDS Tom` | `INVALID INPUT : no such user exists` |

---

### 5. `SUGGEST_FRIENDS <username> <N>`

#### **Valid Input**
- `<username>` must exist.  
- `<N>` must be an integer ≥ 0.  
- Suggests up to `N` users based on **mutual friends** (descending order).  
- Example:
  ```
  SUGGEST_FRIENDS Alice 3
  ```

#### **Valid Outputs**
```
charlie
eve
```
If no mutual friends:
```
User has no mutual friends :(
```

#### **Invalid Cases**
| Case | Example | Output |
|------|----------|--------|
| User doesn’t exist | `SUGGEST_FRIENDS Tom 3` | `INVALID INPUT : no such user exists` |
| Missing N | `SUGGEST_FRIENDS Alice` | `INVALID INPUT : N must be an integer` |
| Non-integer N | `SUGGEST_FRIENDS Alice hi` | `INVALID INPUT : N must be an integer` |

---

### 6. `OUTPUT_POSTS <username> <N>`

#### **Valid Input**
- `<username>` must exist.  
- `<N>` must be an integer ≥ 0 or equal to -1.  
- Prints most recent `N` posts (reverse chronological). 
- If N is -1 , prints all posts in chronological order. 
- Example:
  ```
  OUTPUT_POSTS Alice 3
  ```

#### **Valid Output**
```
Had a great day!
Hello everyone!
Good morning!
```
If user has no posts:
```
No posts
```

#### **Invalid Cases**
| Case | Example | Output |
|------|----------|--------|
| User not found | `OUTPUT_POSTS Tom 3` | `User not found` |
| Missing N | `OUTPUT_POSTS Alice` | `INVALID INPUT : N must be an integer` |
| Non-integer N | `OUTPUT_POSTS Alice hi` | `INVALID INPUT : N must be an integer` |

---

### 7. `DEGREES_OF_SEPARATION <user1> <user2>`

#### **Valid Input**
- Both users must exist.  
- Displays shortest friendship distance between them (via BFS).  
- Example:
  ```
  DEGREES_OF_SEPARATION Alice Charlie
  ```

#### **Valid Outputs**
| Scenario | Output |
|-----------|---------|
| Connected by 2 hops | `2` |
| Same user entered | `same user provided` followed by `0` |
| No connection found | `No connection found` followed by `-1` |

#### **Invalid Cases**
| Case | Example | Output |
|------|----------|--------|
| One or both users don’t exist | `DEGREES_OF_SEPARATION Alice Tom` | `INVALID INPUT : either one or both the users are non-existent` |

---

### 8. `EXIT`

####  **Valid Input**
```
EXIT
```
#### **Effect**
Stops the program.

---
