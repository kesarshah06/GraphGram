#pragma once
#include <iostream>
#include <string>
#include <ctime>
#include <sstream>
#include <algorithm>

using namespace std;


void helper() {
    cout << "\n=========== GraphGram Command Reference ===========\n\n";

    cout << " - User Management\n";
    cout << "    ADD_USER <username>           : Create a new user\n";
    cout << "    OPEN <username>               : Log in as an existing user\n";
    cout << "    CLOSE                         : Log out of the current user\n";
    cout << "    PRINT                         : Display the current social graph\n";
    cout << "    LIST_ALL                      : Display all registered users\n\n";

    cout << " - Friendship Operations\n";
    cout << "    ADD_FRIEND <user1> <user2>    : Connect two users as friends\n";
    cout << "    LIST_FRIENDS [username]       : Show all friends of a user\n";
    cout << "    DEGREES_OF_SEPASRATION <user1> <user2>    : Find degrees of separation between two users\n";
    cout << "    MUTUALS <user1> <user2>       : Show the number of mutual friends between two users\n";
    cout << "    SUGGEST_FRIENDS [username] [n]        : Suggest up to n potential friends (based on mutual friends)\n\n";

    cout << " - Post Operations\n";
    cout << "    ADD_POST [username] <text>    : Create a new post for a user\n";
    cout << "    OUTPUT_POSTS [username] [n]      : View the n most recent posts (AVL feed)\n";
    cout << "    TRENDING [n]                  : Show top n users with the most posts\n\n";

    cout << " - General Commands\n";
    cout << "    HELP                          : Show this list of valid commands\n";
    cout << "    EXIT                          : Exit GraphGram\n\n";

    cout << "-------------------------------------------------------\n";
    cout << " Notes:\n";
    cout << "  • Commands are NOT case-sensitive.\n";
    cout << "  • If you're logged in, you can omit the username in commands.\n";
    cout << "  • Friend suggestions are ranked by number of mutual friends.\n";
    cout << "  • TRENDING ranks users by total number of posts.\n";
    cout << "-------------------------------------------------------\n\n";

    cout << "Tip: Start with ADD_USER <name> to begin your network.\n";
    cout << "-------------------------------------------------------\n\n";
}

string Time(long long ms) {
    time_t t = ms / 1000;
    char buf[80];
    tm *ltm = localtime(&t);
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", ltm);
    return string(buf);
}


bool isInteger(const string& s) {
    if (s.empty()) return false;
    int start = 0;
    if (s[0] == '-') start = 1;
    return start < (int)s.size() && all_of(s.begin() + start, s.end(), ::isdigit);
}