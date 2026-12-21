#pragma once
#include "common.h"

class HashStore : public Store {
    struct Node { Transaction t; Node* next; };
    Node** buckets;
    int capacity, count;

    int hashOf(int id) const {
        unsigned h = (unsigned)id * 2654435761u;   // scramble the bits
        h ^= h >> 16;
        return h & (capacity - 1);                 // capacity is a power of 2
    }
    void rehash() {                                // double and relink nodes
        int oldCapacity = capacity;
        Node** old = buckets;
        capacity *= 2;
        buckets = new Node*[capacity]();
        for (int i = 0; i < oldCapacity; i++) {
            Node* n = old[i];
            while (n) {
                Node* next = n->next;
                int h = hashOf(n->t.id);
                n->next = buckets[h];
                buckets[h] = n;
                n = next;
            }
        }
        delete[] old;
    }
public:
    long long collisions = 0;

    HashStore() : buckets(new Node*[16]()), capacity(16), count(0) {}
    ~HashStore() {
        for (int i = 0; i < capacity; i++)
            while (buckets[i]) {
                Node* n = buckets[i];
                buckets[i] = n->next;
                delete n;
            }
        delete[] buckets;
    }
    void insert(const Transaction& t) override {   // O(1) average
        if (count + 1 > capacity * 3 / 4) rehash(); // load factor 0.75
        int h = hashOf(t.id);
        if (buckets[h]) collisions++;
        buckets[h] = new Node{t, buckets[h]};      // add at head of chain
        count++;
    }
    Transaction* find(int id) override {           // O(1) average
        for (Node* n = buckets[hashOf(id)]; n; n = n->next)
            if (n->t.id == id) return &n->t;
        return nullptr;
    }
    bool remove(int id) override {                 // O(1) average
        Node** link = &buckets[hashOf(id)];
        while (*link && (*link)->t.id != id) link = &(*link)->next;
        if (!*link) return false;
        Node* dead = *link;
        *link = dead->next;                        // bypass the node
        delete dead;
        count--;
        return true;
    }
    void statement(int account, long long from, long long to, List& out) override {
        for (int i = 0; i < capacity; i++)         // full scan: O(n + buckets)
            for (Node* n = buckets[i]; n; n = n->next)
                if (n->t.account == account && n->t.ts >= from && n->t.ts <= to)
                    out.push(n->t);
    }
};