#pragma once
#include <iostream>

class Node {
public:
    int id;
    Node* left = nullptr;
    Node* right = nullptr;
    Node(int value) : id(value) {}
};

class ObstacleTree {
    Node* root = nullptr;

    Node* insert(Node* node, int id) {
        if (!node) return new Node(id);
        if (id < node->id) node->left = insert(node->left, id);
        else if (id > node->id) node->right = insert(node->right, id);
        return node;
    }

    bool search(Node* node, int id) const {
        if (!node) return false;
        if (node->id == id) return true;
        if (id < node->id) return search(node->left, id);
        return search(node->right, id);
    }

    void inorder(Node* node) const {
        if (!node) return;
        inorder(node->left);
        std::cout << node->id << " ";
        inorder(node->right);
    }

    void clear(Node* node) {
        if (!node) return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    ~ObstacleTree() { clear(root); }
    void add(int id) { root = insert(root, id); }
    bool check(int id) const { return search(root, id); }
    void show() const { inorder(root); std::cout << "\n"; }
};
