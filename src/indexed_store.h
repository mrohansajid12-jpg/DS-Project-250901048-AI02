#pragma once
#include "hash_store.h"
#include "avl_store.h"

class IndexedStore : public Store {
    HashStore byId;    // for ID operations
    AVLStore byDate;   // for statements
public:
    void insert(const Transaction& t) override {
        byId.insert(t);
        byDate.insert(t);
    }
    Transaction* find(int id) override { return byId.find(id); }
    bool remove(int id) override {
        Transaction* t = byId.find(id);
        if (!t) return false;
        byDate.removeKey(*t);    // O(log n), no full search
        return byId.remove(id);
    }
    void statement(int account, long long from, long long to, List& out) override {
        byDate.statement(account, from, to, out);
    }
};