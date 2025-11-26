#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include "SocialNetwork.hpp"
#include "Helper.hpp"

using namespace std;


int main() {

    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Manager sn;
    User* current_user = nullptr;

    cout << "   Welcome to GraphGram\n";
    cout << "   List of valid commands is given below\n";
    helper();

    while (true) {
        string line;
        getline(cin, line);  
        stringstream ss(line);
        string op;
        ss >> op;

        transform(op.begin(), op.end(), op.begin(), ::toupper);

        if (op == "ADD_USER") {
            string name; 
            if (!(ss >> name)) { 
                cout << "ERROR : No username given.\n"; 
                continue; 
            }
            string s = name;
            transform(name.begin(), name.end(), name.begin(), ::toupper);
            sn.addUser(s, name);
        }

        else if (op == "OPEN") {
            string name; 
            if (!(ss >> name)) { 
                cout << "ERROR : No username given.\n"; 
                continue; 
            }
            string s = name;
            transform(name.begin(), name.end(), name.begin(), ::toupper);
            User* u = sn.getUser(s, name);
            if (u) {
                current_user = u;
                cout << "Welcome, " << current_user->username << "!\n";
            } else {
                continue;
            }
        }

        else if (op == "CLOSE") {
            if (current_user == nullptr) {
                cout << "ERROR : No user is currently logged in.\n";
            } else { 
                cout << "User " << current_user->username << " is now logged out.\n"; 
                current_user = nullptr;
            }
        }

        else if (op == "LIST_FRIENDS") {
            string name;
            if (current_user != nullptr) {
                name = current_user->username;
            } else {
                if (!(ss >> name)) {
                    cout << "ERROR : No username given.\n";
                    continue;
                }
            }
            string s = name;
            transform(name.begin(), name.end(), name.begin(), ::toupper);
            sn.listFriends(s, name);
        }

        else if (op == "ADD_POST") {
            string name;
            if (current_user != nullptr) {
                name = current_user->username;
            } else {
                if (!(ss >> name)) {
                    cout << "ERROR : No username given.\n";
                    continue;
                }
            }
            string s = name;
            transform(name.begin(), name.end(), name.begin(), ::toupper);
            string content; 
            getline(ss, content);
            content.erase(0, content.find_first_not_of(" \t\n\r\f\v"));
            content.erase(content.find_last_not_of(" \t\n\r\f\v") + 1);

            if (content.empty()) { 
                cout << "ERROR : Empty string detected\n"; 
                continue;
            }

            sn.addPost(s, name, content);
        }

        else if (op == "SUGGEST_FRIENDS" || op == "OUTPUT_POSTS") {
            string name;
            if (current_user != nullptr) {
                name = current_user->username;
            } else {
                if (!(ss >> name)) {
                    cout << "ERROR : No username given.\n";
                    continue;
                }
            }

            string s = name;
            transform(name.begin(), name.end(), name.begin(), ::toupper);
            string id;

            getline(ss, id);  
            id.erase(0, id.find_first_not_of(" \t\n\r\f\v")); 
            id.erase(id.find_last_not_of(" \t\n\r\f\v") + 1); 

            if (id.empty()) {
                cout << "ERROR: No integer given\n";
                continue;
            }

            if (isInteger(id)) {
                int val = stoi(id);
                if (val < -1) {
                    cout << "ERROR : Invalid integer\n";
                    continue;
                }
                if (op == "SUGGEST_FRIENDS") sn.suggestFriends(s, name, val);
                if (op == "OUTPUT_POSTS") sn.viewPosts(s, name, val);
            } else {
                cout << "ERROR : Invalid integer\n";
            }
        }

        else if (op == "PRINT") {
            sn.printG();
        }

        else if (op == "ADD_FRIEND" || op == "DEGREES_OF_SEPARATION" || op == "MUTUALS") {
            string name;
            if (current_user != nullptr) {
                name = current_user->username;
            } else {
                if (!(ss >> name)) {
                    cout << "ERROR : Missing first username.\n";
                    continue;
                }
            }

            string s1 = name;
            transform(name.begin(), name.end(), name.begin(), ::toupper);

            string user2; 
            getline(ss, user2);
            user2.erase(0, user2.find_first_not_of(" \t\n\r\f\v"));
            user2.erase(user2.find_last_not_of(" \t\n\r\f\v") + 1);

            if (user2.empty()) { 
                cout << "ERROR : Missing second username.\n"; 
                continue;
            }

            string s2 = user2;
            transform(user2.begin(), user2.end(), user2.begin(), ::toupper);

            if (op == "ADD_FRIEND") sn.addFriend(s1, name, s2, user2);
            if (op == "DEGREES_OF_SEPARATION") sn.doseparation(s1, name,s2, user2);
            if (op == "MUTUALS") sn.mutual(s1, name,s2, user2);
        }

        else if(op == "LIST_ALL"){
            sn.ls();
        }

        else if(op == "TRENDING"){
            string id;
            getline(ss, id);  
            id.erase(0, id.find_first_not_of(" \t\n\r\f\v")); 
            id.erase(id.find_last_not_of(" \t\n\r\f\v") + 1); 

            if (id.empty()) {
                cout << "ERROR: No integer given\n";
                continue;
            }

            if (isInteger(id)) {
                int val = stoi(id);
                if (val < -1) {
                    cout << "ERROR : Invalid integer\n";
                    continue;
                }
                sn.trending(val);
            } else {
                cout << "ERROR : Invalid integer\n";
            }
        }

        else if (op == "HELP") helper();
        else if (op == "EXIT") break;
        else { 
            cout << "\nINVALID COMMAND\n"; 
            helper(); 
        }
    }
}
