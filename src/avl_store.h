#pragma once
#include "common.h"

class AVLStore : public Store {
    struct Node { Transaction t; Node* left; Node* right; int h; };
    Node* root = nullptr;

    // Order: account, then timestamp, then ID
    static bool less(const Transaction& a, const Transaction& b) {
        if (a.account != b.account) return a.account < b.account;
        if (a.ts != b.ts) return a.ts < b.ts;
        return a.id < b.id;
    }
    static int ht(Node* n) { return n ? n->h : 0; }
    static void update(Node* n) {
        int l = ht(n->left), r = ht(n->right);
        n->h = 1 + (l > r ? l : r);
    }
    Node* rotateRight(Node* y) {
        Node* x = y->left;
        y->left = x->right;
        x->right = y;
        update(y); update(x);
        rotations++;
        return x;
    }
    Node* rotateLeft(Node* x) {
        Node* y = x->right;
        x->right = y->left;
        y->left = x;
        update(x); update(y);
        rotations++;
        return y;
    }
    Node* balance(Node* n) {
        update(n);
        int diff = ht(n->left) - ht(n->right);
        if (diff > 1) {                                   // left heavy
            if (ht(n->left->left) < ht(n->left->right))   // LR case
                n->left = rotateLeft(n->left);
            return rotateRight(n);
        }
        if (diff < -1) {                                  // right heavy
            if (ht(n->right->right) < ht(n->right->left)) // RL case
                n->right = rotateRight(n->right);
            return rotateLeft(n);
        }
        return n;
    }
    Node* add(Node* n, const Transaction& t) {
        if (!n) return new Node{t, nullptr, nullptr, 1};
        if (less(t, n->t)) n->left = add(n->left, t);
        else n->right = add(n->right, t);
        return balance(n);
    }
    Node* erase(Node* n, const Transaction key) {
        if (!n) return nullptr;
        if (less(key, n->t)) n->left = erase(n->left, key);
        else if (less(n->t, key)) n->right = erase(n->right, key);
        else if (!n->left || !n->right) {                 // 0 or 1 child
            Node* child = n->left ? n->left : n->right;
            delete n;
            return child;
        } else {                                          // 2 children
            Node* s = n->right;
            while (s->left) s = s->left;                  // successor
            n->t = s->t;
            n->right = erase(n->right, s->t);
        }
        return balance(n);
    }
    static Node* search(Node* n, int id) {                // O(n): not ordered by ID
        if (!n || n->t.id == id) return n;
        Node* found = search(n->left, id);
        return found ? found : search(n->right, id);
    }
    static void range(Node* n, int acc, long long from, long long to, List& out) {
        if (!n) return;
        const Transaction& t = n->t;
        bool afterStart = t.account > acc || (t.account == acc && t.ts >= from);
        bool beforeEnd = t.account < acc || (t.account == acc && t.ts <= to);
        if (afterStart) range(n->left, acc, from, to, out);
        if (afterStart && beforeEnd) out.push(t);
        if (beforeEnd) range(n->right, acc, from, to, out);
    }
    static void destroy(Node* n) {
        if (!n) return;
        destroy(n->left);
        destroy(n->right);
        delete n;
    }
public:
    long long rotations = 0;
    ~AVLStore() { destroy(root); }
    int height() const { return ht(root); }
    void removeKey(const Transaction& t) { root = erase(root, t); }

    void insert(const Transaction& t) override { root = add(root, t); }  // O(log n)
    Transaction* find(int id) override {
        Node* n = search(root, id);
        return n ? &n->t : nullptr;
    }
    bool remove(int id) override {          // O(n) search + O(log n) delete
        Transaction* t = find(id);
        if (!t) return false;
        root = erase(root, *t);
        return true;
    }
    void statement(int account, long long from, long long to, List& out) override {
        range(root, account, from, to, out);              // O(log n + k)
    }
};