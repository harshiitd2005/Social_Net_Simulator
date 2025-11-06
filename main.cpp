#include "commands.hpp"
#include <iostream>
#include <vector>
#include <string>
#include <sstream>  // for stringstream
#include <cctype>   // for isspace()
using namespace std;

// Function to print all available commands
void print() {
    cout << "--- Social Net Simulator Commands ---" << endl << endl;
    cout << "Social Network Operations:" << endl << endl;
    cout << "ADD_USER <username>" << endl;
    cout << "ADD_FRIEND <username1> <username2>" << endl;
    cout << "LIST_FRIENDS <username>" << endl;
    cout << "SUGGEST_FRIENDS <username> <N>" << endl;
    cout << "DEGREES_OF_SEPARATION <username1> <username2>" << endl << endl;
    cout << "User Content Operations:" << endl << endl;
    cout << "ADD_POST <username> \"<post_content>\"" << endl;
    cout << "OUTPUT_POSTS <username> <N>" << endl << endl;
    cout << "EXIT" << endl;
    cout << "-------------------------------------------" << endl;
}

int main() {
    string line;
    print(); // show command list at start

    while (getline(cin, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string cmd;
        ss >> cmd;

        if (cmd == "ADD_USER") {
            string username; ss >> username;
            if (username.empty()) {
                cout << "Usage: ADD_USER <username>\n";
                continue;
            }
            adduser(username);
        }

        else if (cmd == "ADD_FRIEND") {
            string u1, u2; ss >> u1 >> u2;
            if (u1.empty() || u2.empty()) {
                cout << "Usage: ADD_FRIEND <username1> <username2>\n";
                continue;
            }
            addfriend(u1, u2);
        }

        else if (cmd == "LIST_FRIENDS") {
            string username; ss >> username;
            if (username.empty()) {
                cout << "Usage: LIST_FRIENDS <username>\n";
                continue;
            }
            listfriends(username);
        }

        else if (cmd == "SUGGEST_FRIENDS") {
            string username; int N;
            ss >> username >> N;
            if (username.empty() || ss.fail()) {
                cout << "Usage: SUGGEST_FRIENDS <username> <N>\n";
                continue;
            }
            suggestfriends(username, N);
        }

        else if (cmd == "DEGREES_OF_SEPARATION") {
            string u1, u2; ss >> u1 >> u2;
            if (u1.empty() || u2.empty()) {
                cout << "Usage: DEGREES_OF_SEPARATION <username1> <username2>\n";
                continue;
            }
            cout << degreesofsep(u1, u2) <<endl;
        }

        else if (cmd == "ADD_POST") {
            string username;
            ss >> username;

            string content;
            getline(ss, content);

            if (username.empty() || content.empty()) {
                cout << "Usage: ADD_POST <username> <post content>\n";
                continue;
            }
            addpost(username, content);
        }

        else if (cmd == "OUTPUT_POSTS") {
            string username; int N;
            ss >> username >> N;
            if (username.empty() || ss.fail()) {
                cout << "Usage: OUTPUT_POSTS <username> <N>\n";
                continue;
            }
            outputposts(username, N);
        }

        else if (cmd == "EXIT") {
            cout << "Exiting Social Network Simulator...\n";
            break;
        }

        else {
            cout << "Unknown command. Commands are case-sensitive.\n";
        }
    }

    return 0;
}
