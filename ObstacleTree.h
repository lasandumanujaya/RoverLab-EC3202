#pragma once
#include "Grid.h"

class ObstacleTree {
    class Node {
    public:
        int id;
        Node* left;
        Node* right;
    };

    Node nodes[Cells + 1];
    Node* root;

    Node* find(Node* p, int id) const {
        if (!p || p->id == id) return p;
        if (id < p->id) return find(p->left, id);
        return find(p->right, id);
    }

    Node* insert(Node* p, int id) {
        if (!p) {
            nodes[id] = {id, nullptr, nullptr};
            return &nodes[id];
        }
        if (id < p->id) p->left = insert(p->left, id);
        if (id > p->id) p->right = insert(p->right, id);
        return p;
    }

    Node* erase(Node* p, int id) {
        if (!p) return nullptr;
        if (id < p->id) p->left = erase(p->left, id);
        else if (id > p->id) p->right = erase(p->right, id);
        else {
            if (!p->left) return p->right;
            if (!p->right) return p->left;
            Node* next = p->right;
            while (next->left) next = next->left;
            next->right = erase(p->right, next->id);
            next->left = p->left;
            return next;
        }
        return p;
    }

    void inorder(Node* p, int ids[], int& count) const {
        if (!p) return;
        inorder(p->left, ids, count);
        ids[count++] = p->id;
        inorder(p->right, ids, count);
    }

public:
    void clear() { root = nullptr; }
    bool contains(int id) const { return find(root, id) != nullptr; }
    void add(int id) { root = insert(root, id); }
    void remove(int id) { root = erase(root, id); }
    int rootId() const { return root ? root->id : 0; }

    int child(int id, bool right) const {
        Node* p = find(root, id);
        if (!p) return 0;
        p = right ? p->right : p->left;
        return p ? p->id : 0;
    }

    int sorted(int ids[]) const {
        int count = 0;
        inorder(root, ids, count);
        return count;
    }
};
