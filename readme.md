🧩 Social Network Simulator
1. Introduction

This project implements a simplified in-memory social network simulator in C++.
It allows users to create profiles, connect as friends, post updates, and explore relationships within the network.

The goal is to model how users and their connections form a dynamic graph, and to efficiently support queries such as friend suggestions, degrees of separation, and post retrievals.

This project uses custom-implemented data structures (like graphs, trees, and adjacency lists) instead of STL containers for core logic — reinforcing understanding of memory management, graph traversal, and search algorithms.

2. System Architecture

The system is built around a few core, custom classes and structures:

🧱 User Graph

--> Each user is represented as a node.
--> Friendships are modeled as bidirectional edges.
--> The graph enables traversal for friend lists, suggestions, and shortest paths.

🌳 Post Management (AVL Tree)

--> Each user’s posts are stored in an AVL tree (self-balancing binary search tree).
--> Allows efficient retrieval of the most recent N posts in O(log n) time.

⚙️ Command Parser

--> Interprets user commands line-by-line.
--> Each command triggers corresponding functions from commands.hpp.

📦 File Structure
main.cpp          → Handles input, command parsing, and dispatch.
commands.hpp      → Contains all network and post operations.
graph.hpp         → Defines user node and graph structure.
avl.hpp           → Manages posts with AVL trees.
Makefile          → Builds the project (tested on C++17).

3. Compilation and Execution
🧰 Requirements

--> Tested with C++17 or later.
--> Works in MINGW64, Linux, or macOS terminals.

🧭 Navigate to Project Directory

Example for MINGW64:
cd /c/Users/Harsh\ Gautam/OneDrive/Documents/IITD/SEM\ 3/COL106/C++/assignment2

🏗️ Compilation

make

This compiles all .cpp files and creates an executable named:
socialnetsimu

🧹 Clean Build
make clean
Removes all .o files and the executable.

▶️ Run the Simulator
./socialnetsim

The program will display a list of available commands and wait for user input.

4. Command Reference
Command	                                                              Description
ADD_USER <username>	                                                  Adds a new user to the network.
ADD_FRIEND <username1> <username2>	                                  Creates a friendship link between two users.
LIST_FRIENDS <username>                                               Displays all friends of a given user.
SUGGEST_FRIENDS <username> <N>	                                      Suggests up to N new friends based on mutual connections.
DEGREES_OF_SEPARATION <username1> <username2>	                      Prints the minimum degree of separation between two users (BFS).
ADD_POST <username> <post content>	                                  Adds a new post for a user. (No quotes required.)
OUTPUT_POSTS <username> <N>	                                          Displays up to N most recent posts from the user. Use -1 for all.
EXIT	                                                              Safely terminates the simulator.

5. Input Handling and Edge Cases

The system is designed to handle a wide range of invalid or boundary cases gracefully, ensuring it never crashes and always prints meaningful feedback.

✅ Edge Cases Covered
Scenario	                                                          How It’s Handled
Adding a user that already exists	                                  Prints an error message and skips.
Adding a friend when either user doesn’t exist	                      Displays "User not found" and ignores the command.
Adding a friend twice	                                              Prevents duplication; friendship edges are unique.
Listing friends for a non-existent user	                              Prints "User does not exist".
Suggesting friends when none are available	                          Returns no suggestions gracefully.
DEGREES_OF_SEPARATION between unconnected users	                      Returns -1 instead of crashing.
Posting for non-existent users	                                      Skips command with "User not found".
Requesting more posts than available	                              Prints all available posts without error.
Empty or malformed input	                                          Displays "Usage:" message or "Unknown command".
Case sensitivity	                                                  Commands must match exactly (e.g., ADD_USER, not add_user).
Trailing spaces or missing arguments	                              Ignored safely after validation.

All error and validation logic resides in commands.hpp, ensuring the main input loop stays clean and beginner-friendly.

6. Learning Outcomes

Through this project, we learned how to:

--> Design and manipulate graphs for social connections.
--> Implement self-balancing AVL trees for ordered post storage.
--> Use custom classes and dynamic memory responsibly.
--> Parse and validate user commands with stringstream.
--> Handle complex edge cases in real-time user input systems.
--> Build and organize a multi-file C++ project with a Makefile.

7. Example Interaction
>> ADD_USER harsh
>> ADD_USER rishav
>> ADD_USER lakshay
>> ADD_FRIEND harsh rishav
>> ADD_FRIEND rishav lakshay
>> SUGGEST_FRIENDS harsh 10
lakshay
>> DEGREES_OF_SEPARATION harsh lakshay
2
>> ADD_POST harsh Good morning everyone
>> ADD_POST harsh Hello world
>> OUTPUT_POSTS harsh -1
Hello world
Good morning everyone
>> EXIT
Exiting Social Network Simulator...



