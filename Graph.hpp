#pragma once
#include <iostream>
#include <unordered_map>
#include <string>
#include <vector>
#include <queue>
#include <algorithm>
#include <utility>

using namespace std;


struct Node{
    string name;
    Node* next;
    Node(string n) : name(n), next(nullptr) {}
};

class Graph {
public:
    unordered_map<string, Node*> adjList;

    Graph() {}

    ~Graph() {
        for (auto& pair : adjList) {
            Node* curr = pair.second;
            while (curr) {
                Node* temp = curr;
                curr = curr->next;
                delete temp;
            }
        }
    }

    void addNode(const string& username) {
        if (!adjList.count(username)) {
            adjList[username] = nullptr;
            return;
        }
        cout << username << " already exists ;)" << endl;
        return;
    }

    void addEdge(string user1, string user2) {
        if (user1 == user2){
            cout << "You can’t be friends with yourself -_-" << endl;
            return;
        }

        if (adjList.find(user1) == adjList.end()) {
            cout << user1 << " does not exist." << endl;
            return;
        }

        if (adjList.find(user2) == adjList.end()) {
            cout << user2 << " does not exist." << endl;
            return;
        }
        Node* n1 = adjList[user1];
        Node* n2 = adjList[user2];

        if(areFriends(user1, user2)) {
            cout << user1 << " and " << user2 << " are already friends." << endl;
            return;
        }

        Node* f1 = new Node(user2);
        f1->next = n1;
        adjList[user1] = f1;
        Node* f2 = new Node(user1);
        f2->next = n2;
        adjList[user2] = f2;
        cout << user1 << " and " << user2 << " are now friends ^_^" << "\n";
        return;
    }

    bool areFriends(string user1, string user2) {
        Node* curr = adjList[user1];
        while (curr) {
            if (curr->name == user2) {
                return true;
            }
            curr = curr->next;
        }
        return false;
    }

    vector<string> getFriendsList(const string& user) {
        vector<string> friends;
        Node* curr = adjList[user];
        while (curr) {
            friends.push_back(curr->name);
            curr = curr->next;
        }
        return friends;
    }

    void listFriends(const string& user) {
        if (!adjList.count(user)) {
            cout << user << " does not exist." << endl;
            return;
        }
        Node* curr = adjList[user];
        if(!curr) {
            cout << user << " has no friends :(" << endl;
            return;
        }
        cout << user << "'s friends: ";
        vector<string> friends = getFriendsList(user);
        sort(friends.begin(), friends.end());
        for (int i=0; i<friends.size()-1; i++) {
            cout << friends[i] << " || ";
        }
        cout << friends[friends.size()-1] << "\n";
    }

    void suggestFriends(const string& user, int n) {
        if (!adjList.count(user)) {
            cout << user << " does not exist." << endl;
            return;
        }

        unordered_map<string, int> mutualFriendCount;
        Node* curr = adjList[user];
        unordered_map<string, bool> userFriends;
        vector<string> friends = getFriendsList(user);

        for (string f : friends)
            userFriends[f] = true;

        while (curr) {
            Node* friendNode = adjList[curr->name];
            while (friendNode) {
                if (friendNode->name != user && !userFriends[friendNode->name]) {
                    mutualFriendCount[friendNode->name]++;
                }
                friendNode = friendNode->next;
            }
            curr = curr->next;
        }

        if (mutualFriendCount.empty()) {
            cout << "No friend suggestions for " << user << " :(" << endl;
            return;
        }

        auto cmp = [](const pair<string, int>& a, const pair<string, int>& b) {
            if (a.second == b.second)
                return a.first < b.first; 
            return a.second > b.second;   
        };

        priority_queue<pair<string, int>, vector<pair<string, int>>, decltype(cmp)> pq(cmp);

        if(n == -1 || n > mutualFriendCount.size()) n = mutualFriendCount.size();
        for (auto& entry : mutualFriendCount) {
            pq.push(entry);
            if (pq.size() > n) {
                pq.pop();
            }   
        }
        
        if (pq.empty()) {
            cout << "No suggestions available T_T" << endl;
            return;
        }

        cout << "I have " << pq.size() << " suggestions for you!" << endl;
        vector<pair<string, int>> flag;
        while (!pq.empty()) {
            flag.push_back(pq.top());
            pq.pop();
        }
        for(int i=flag.size()-1; i>=0; i--){
            cout << flag[i].first << " (" << flag[i].second << " mutual friends) ";
            if(i > 0) cout << "|| ";
        }
        cout << endl;
    }

    void connections(string user1, string user2){

        if (user1 == user2){
            cout << "You can’t be friends with yourself -_-" << endl;
            return;
        }

        if (adjList.find(user1) == adjList.end()) {
            cout << user1 << " does not exist." << endl;
            return;
        }

        if (adjList.find(user2) == adjList.end()) {
            cout << user2 << " does not exist." << endl;
            return;
        }

        int out = 0;
        Node* curr = adjList[user1];
        unordered_map<string, bool> userFriends;
        vector<string> friends = getFriendsList(user1);

        for (string f : friends)
            userFriends[f] = true;

        curr = adjList[user2];

        while(curr){
            if (curr->name != user1 && userFriends[curr->name]) {
                out++;
            }
            curr = curr->next;
        }

        if(out == 0){
            cout << user1 << " and " << user2 << " have no common friends -.-'" << "\n";
            return;
        }

        cout << user1 << " and " << user2 << " have " << out << " common friends." << "\n";

    }

    void DegreeofSep(string user1, string user2){

        if (adjList.find(user1) == adjList.end()) {
            cout << user1 << " does not exist." << endl;
            return;
        }

        if (adjList.find(user2) == adjList.end()) {
            cout << user2 << " does not exist." << endl;
            return;
        }

        if (user1 == user2){
            cout << "Degrees of separation between " << user1 << " and " << user2 << ": 0" << endl;
            return;
        }

        unordered_map<string, int> distance;
        queue<string> q;
        q.push(user1);
        distance[user1] = 0;

        while (!q.empty()) {
            string curr = q.front();
            q.pop();

            Node* neighbor = adjList[curr];
            while (neighbor) {
                if (distance.find(neighbor->name) == distance.end()) {
                    distance[neighbor->name] = distance[curr] + 1;
                    q.push(neighbor->name);
                }
                neighbor = neighbor->next;
            }
        }

        if (distance.find(user2) != distance.end()) {
            cout << "Degrees of separation between " << user1 << " and " << user2 << ": " << distance[user2] << endl;
        } else {
            cout << "Degrees of separation between " << user1 << " and " << user2 << ": -1" << endl;
            cout << "(No connection between " << user1 << " and " << user2 << ")" << endl;
        }
    }

    void printGraph() {
        for (auto& pair : adjList) {
            cout << pair.first << ": ";
            Node* curr = pair.second;
            while (curr) {
                cout << curr->name << " -> ";
                curr = curr->next;
            }
            cout << "nullptr" << endl;
        }
    }
};