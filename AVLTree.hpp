#pragma once
#include <iostream>
#include <string>
#include <algorithm>
#include "Helper.hpp"

using namespace std;

struct Post{
    string content;
    long long time;
    Post* left;
    Post* right;
    int height;
    Post(string n, long long t) : content(n), time(t), left(nullptr), right(nullptr), height(0) {}
};

class Feed {
private:
    Post* root;

    int height(Post* N) {
        if (N == nullptr)
            return -1;
        return N->height;
    }

    Post* rightRotate(Post* y) {
        Post* x = y->left;
        Post* T2 = x->right;

        // Perform rotation
        x->right = y;
        y->left = T2;

        // Update heights
        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        // Return new root
        return x;
    }

    Post* leftRotate(Post* x) {
        Post* y = x->right;
        Post* T2 = y->left;

        // Perform rotation
        y->left = x;
        x->right = T2;

        // Update heights
        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        // Return new root
        return y;
    }

    int getBalance(Post* N) {
        if (!N) return 0;
        return height(N->left) - height(N->right);
    }

    Post* insertHelper(Post* node, string content, long long time) {
        if(!node){
            Post* n = new Post(content, time);
            return n;
        }
        if(time < node->time){
            node->left = insertHelper(node->left, content, time);
        }
        else if(time > node->time) {
            node->right = insertHelper(node->right, content, time);
        }
        else return node;
        node->height = 1 + max(height(node->left), height(node->right));
        int b = getBalance(node);
        if(b > 1 && time < node->left->time){
            return rightRotate(node);
        }
        if(b < -1 && time > node->right->time){
            return leftRotate(node);
        }
        if(b > 1 && time > node->left->time){
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }
        if(b < -1 && time < node->right->time){
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }
        return node;
    }

    void deleteTree(Post* node) {
        if (node != nullptr) {
            deleteTree(node->left);
            deleteTree(node->right);
            delete node;
        }
    }

public:
    Feed() {
        root = nullptr;
    }

    ~Feed() {
        deleteTree(root);
    }

    void addPost(string content, long long time) {
        root = insertHelper(root, content, time);
    }

    void outputPost(Post* node, int& n) {
        if(node == nullptr) return;
        outputPost(node->right, n);
        if (n != 0) {
            cout << "Time: " << Time(node->time) << " | Content: " << node->content << endl;
            n--;
        }
        outputPost(node->left, n);
    }

    Post* getRoot() {
        return root;
    }

};
