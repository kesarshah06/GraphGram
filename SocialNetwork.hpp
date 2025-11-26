#pragma once
#include <iostream>
#include <unordered_map>
#include <string>
#include "User.hpp"
#include "Graph.hpp"

using namespace std;

class Manager {
public:
    unordered_map<string, User*> users;
    Graph userGraph;

    Manager() {}

    ~Manager() {
        for (auto& pair : users) {
            delete pair.second;
        }
    }

    void addUser(string username, string s) {
        if (users.find(s) == users.end()) {
            users[s] = new User(username);
            userGraph.addNode(username);
            cout << "User " << username << " is now part of the network :>" << endl;
            return;
        }
        cout << username << "(" << users[s]->username << ")"<< " is already taken :)" << endl;
    }

    void addFriend(string user1,string up1, string user2,string up2) {
        if (users.find(up1) == users.end()){
            cout << user1 << " does not exist." << endl;
            return;
        }

        if (users.find(up2) == users.end()){
            cout << user2 << " does not exist." << endl;
            return;
        }

        userGraph.addEdge(users[up1]->username, users[up2]->username);
    }

    void listFriends(string username, string upp) {
        if (users.find(upp) == users.end()){
            cout << username << " does not exist." << endl;
            return;
        }
        userGraph.listFriends(users[upp]->username);
    }

    void suggestFriends(string username,string upp,  int n) {
        if (users.find(upp) == users.end()){
            cout << username << " does not exist." << endl;
            return;
        }
        userGraph.suggestFriends(users[upp]->username, n);
    }

    void doseparation(string user1,string up1, string user2,string up2) {
        if (users.find(up1) == users.end()){
            cout << user1 << " does not exist." << endl;
            return;
        }

        if (users.find(up2) == users.end()){
            cout << user2 << " does not exist." << endl;
            return;
        }

        userGraph.DegreeofSep(users[up1]->username, users[up2]->username);
    }

    void printG(){
        userGraph.printGraph();
    }

    void addPost(string username,string upp, string content) {
        if (users.find(upp) == users.end()){
            cout << username << " does not exist." << endl;
            return;
        }
        users[upp]->addP(content);
    }

    void viewPosts(string username, string upp, int n) {
        if (users.find(upp) == users.end()){
            cout << username << " does not exist." << endl;
            return;
        }
        users[upp]->viewP(n);
    }

    User* getUser(string username, string s) {
        if (users.find(s) != users.end()) {
            return users[s];  
        }
        cout << "User " << username << " does not exist.\n";
        return nullptr;
    }

    void trending(int n) {
        if (users.empty()) {
            cout << "No users in the network yet :(\n";
            return;
        }

        auto cmp = [](const pair<string, int>& a, const pair<string, int>& b) {
            if (a.second == b.second)
                return a.first > b.first; 
            return a.second > b.second;   
        };

        priority_queue<pair<string, int>, vector<pair<string, int>>, decltype(cmp)> pq(cmp);

        for (auto& entry : users) {
            pq.push({entry.second->username, entry.second->postCount});
            if (pq.size() > n)
                pq.pop();
        }

        if (pq.empty()) {
            cout << "No posts found. Be the first to post something!\n";
            return;
        }

        vector<pair<string, int>> flag;
        while (!pq.empty()) {
            flag.push_back(pq.top());
            pq.pop();
        }

        reverse(flag.begin(), flag.end());

        cout << "Top " << flag.size() << " trending users:\n";
        for (auto& t : flag) {
            cout << " - " << t.first << " (" << t.second << " posts)" << endl;
        }
    }

    void mutual(string user1,string up1, string user2,string up2){
        if (users.find(up1) == users.end()){
            cout << user1 << " does not exist." << endl;
            return;
        }

        if (users.find(up2) == users.end()){
            cout << user2 << " does not exist." << endl;
            return;
        }

        userGraph.connections(users[up1]->username, users[up2]->username);
        return;
    }

    void ls(){
        cout << "Following is the list of our current users: " << "\n";
        for(auto& u : users){
            cout << u.second->username << " ";
        }
        cout << endl;
    }
};