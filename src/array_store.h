#pragma once
#include "common.h"

class ArrayStore : public Store {
    List items;

    int indexOf(int id) {                        // linear search: O(n)
        for (int i = 0; i < items.size(); i++)
            if (items[i].id == id) return i;
        return -1;
    }
public:
    void insert(const Transaction& t) override { items.push(t); }  // O(1) amortized

    Transaction* find(int id) override {
        int i = indexOf(id);
        return i < 0 ? nullptr : &items[i];
    }
    bool remove(int id) override {               // O(n)
        int i = indexOf(id);
        if (i < 0) return false;
        items.removeAt(i);
        return true;
    }
    void statement(int account, long long from, long long to, List& out) override {
        for (int i = 0; i < items.size(); i++)   // O(n)
            if (items[i].account == account && items[i].ts >= from && items[i].ts <= to)
                out.push(items[i]);
    }
};