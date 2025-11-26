#pragma once
#include <iostream>
#include <string>
#include <chrono>
#include "AVLTree.hpp"

using namespace std;

class User{
    
public:
    string username;
    Feed userFeed;
    int postCount;

    User(string name) {
        username = name;
        postCount = 0;
    };

    void addP(string content) {
        using namespace std::chrono;
        long long time = duration_cast<milliseconds>(system_clock::now().time_since_epoch()).count();
        userFeed.addPost(content, time);
        postCount++;
        cout << username << " posted something :))" << endl;
        return;
    }

    void viewP(int n) {
        if(userFeed.getRoot() == nullptr) cout << "The user has not posted anything :(" << "\n";
        userFeed.outputPost(userFeed.getRoot(), n);
        return;
    }

};