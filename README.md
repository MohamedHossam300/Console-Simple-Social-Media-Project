# Console Social Media Project

A console-based social media application written in C++ as a learning project for data structures, object-oriented design, and three-layer architecture. It models users and posts, stores data in text files, and demonstrates graph traversal and text search algorithms.

## Highlights

- User login and user records stored in a text database
- Following relationships modeled as a directed social graph
- BFS-based friend recommendations and user distance calculation
- Full-text post search using token frequencies and cosine similarity
- Trie-based username prefix lookup
- Post creation, editing, deletion, likes, and post filtering by user
- Soft deletion for posts
- Cross-platform path handling and Windows/Linux console helpers
- Separation between screens, business objects, data access, and storage

## Architecture

The project uses a lightweight three-layer design:

```text
Screens
  LoginScreen, MainScreen, UserProfile
  Post viewers and post lists
        |
        v
Business Layer
  User, Posts
        |
        v
Data Access Layer
  UsersDAL, PostsDAL, Trie
        |
        v
Text Files in ./Database
  Users.txt, Posts.txt
```

### Screen layer

`Screens/` contains console UI classes and keyboard/input helpers. `Screen.h` provides shared behavior such as titles, menu choices, screen clearing, and suspended screen output. The Posts screens handle post display and post lists.

### Business layer

`BussinessLayer/` contains the application domain objects:

- `User` represents a user and encapsulates the user's following relationships.
- `Posts` represents a post and handles publishing, editing, deleting, liking, and retrieving posts.

Business objects convert between domain state and the plain structs used by the DAL.

### Data Access Layer

`DAL/` isolates data operations and file storage from the rest of the application:

- `UsersDAL.h` loads users and their following lists, stores user records in memory, and performs authentication lookups.
- `PostsDAL.h` loads, validates, creates, updates, soft-deletes, finds, and lists posts.
- `Trie.h` defines a trie interface for efficient username-prefix searches.

The project uses `#//#` as a field separator in its database files. Post text is escaped so backslashes and line breaks remain on a single database row.

## BFS and Social Recommendations

`User.h` uses Breadth-First Search to traverse the directed following graph. Starting at the current user, BFS visits users one level at a time and marks nodes visited to prevent duplicate traversal.

```text
Current user
    |
    v
Directly followed users (depth 1)
    |
    v
Users followed by those users (depth 2)
    |
    v
Further levels (depth 3+)
```

### Recommendation groups

`RecommendUsers()` runs BFS and organizes discovered users into vectors representing distance levels. Only newly visited users are added, so the result is not polluted by repeated paths or users already visited at a shorter distance.

Time complexity: `O(V + E)` per recommendation run, where `V` is the number of users reached and `E` is the number of following relationships traversed.

### User closeness

`UsersCloseness()` also uses BFS to calculate the shortest number of edges from the current user to every reachable user. The current user is stored with distance `-1` in the returned map as a sentinel value.

```cpp
unordered_map<int, int> distances = currentUser->UsersCloseness();
```

## Search Engine

The post search engine is implemented in `SearchEngine.h` and exposed through `Posts::search(string)`.

At initialization, it loads every active post and creates a token-frequency document for each post:

1. Split post text using spaces.
2. Remove punctuation such as `,`, `.`, `?`, `:`, brackets, and `!`.
3. Convert words to lowercase.
4. Store the word count for each post.
5. Calculate the document squared magnitude from those frequencies.

The query goes through the same cleaning and tokenization process. The engine then calculates similarity for each post document and returns matching post IDs in descending relevance order.

### Relevance formula

The implementation compares query and post vectors using cosine-similarity squared:

```text
(dotProduct / queryMagnitude) *
(dotProduct / documentMagnitude)
```

where:

```text
dotProduct       = sum(queryFrequency[word] * documentFrequency[word])
queryMagnitude   = sum(queryFrequency[word]^2)
documentMagnitude= sum(documentFrequency[word]^2)
```

Posts with no shared terms receive a similarity of zero and are omitted. The remaining IDs are sorted from the most relevant result to the least relevant result.

The search is rebuilt from all active posts for each `Posts::search()` call, so it reflects newly published or edited posts without maintaining a separate search index.

## Data Model

### User record

```text
ID #//# Name #//# Username #//# Password #//# FollowedUserID #//# ...
```

Example:

```text
1#//#Mohamed Hossam#//#mohamed#//#123456#//#2#//#3#//#4
```

### Post record

```text
ID #//# PostText #//# Likes #//# PublisherUserID #//# Deleted
```

Example:

```text
1#//#Just finished learning Binary Search Trees in C++.#//#12#//#1#//#0
```

The post deleted flag enables soft deletion instead of permanently removing a row.

## Features

| Feature | Implementation |
|---|---|
| Authentication | Username/password lookup through `UsersDAL` |
| User lookup | In-memory user map and Trie-backed prefix search |
| Following system | `FollowingIDs` list in each user record |
| Recommendations | BFS over directly followed and indirectly followed users |
| Closeness search | BFS shortest distances over the following graph |
| Publish posts | `Posts::PublishPost` |
| Edit posts | `Posts::EditPost` |
| Delete posts | Soft deletion through `Posts::deletePost` |
| Likes | `Posts::AddLike` |
| Search posts | Token-frequency cosine ranking |
| Filter posts | `Posts::getPostsByUserID` |
| Persistent storage | Plain-text database in `Database/` |

## Project Structure

```text
.
├── BussinessLayer/
│   ├── Posts.h
│   └── User.h
├── DAL/
│   ├── PostsDAL.h
│   ├── Trie.h
│   └── UsersDAL.h
├── Database/
│   ├── Posts.txt
│   └── Users.txt
├── Screens/
│   ├── LoginScreen.h
│   ├── MainScreen.h
│   ├── UserProfile.h
│   ├── Screen.h
│   └── Posts/
│       ├── PostViewer.h
│       └── ShowPostsList.h
├── utils/
│   └── StringLib.h
├── SearchEngine.h
└── main.cpp
```

## Build

The application uses standard C++ and the C++17 filesystem library.

### Linux / macOS

```bash
g++ -std=c++17 -I. main.cpp -o social_media
./social_media
```

### Windows (MinGW)

```powershell
g++ -std=c++17 -I. main.cpp -o social_media.exe
.\social_media.exe
```

Run the executable from the repository root because database paths are relative to `./Database/`.

## Storage Behavior

- `UsersDAL::DatabaseInit()` loads `Database/Users.txt` into memory.
- `PostsDAL::DatabaseInit()` creates `Database/` if it is missing and creates an empty `Posts.txt` if needed.
- Post changes are written back to `Database/Posts.txt`.
- Post deletion is represented by setting `is_deleted` to `true` rather than deleting the database row.

## Complexity Summary

| Operation | Time complexity |
|---|---|
| Load posts | `O(P)` |
| Find post by ID | `O(log P)` for the backing ordered map |
| BFS recommendation | `O(V + E)` |
| BFS closeness | `O(V + E)` |
| Search initialization | `O(P × W)` |
| Rank all posts for a query | `O(P × Q)` average, because of shared word-frequency maps |
| Trie prefix lookup | Depends on prefix length and matching subtree |

## Contributing

This project is suitable for adding features and improving the implementation. Good next steps include:

- Completing the missing method implementations and screen flows
- Adding unit tests for BFS and search relevance
- Adding a proper build system or CMake configuration
- Adding hash-based or index-based search for larger datasets
- Adding follower and mutual-follow relationships
- Storing passwords with a one-way hash instead of plain text
- Adding file locking or a database engine for concurrency
- Improving search ranking with stop-word removal and stemming

## License

No license is currently specified. Add a license before using or distributing the project outside a learning environment.
