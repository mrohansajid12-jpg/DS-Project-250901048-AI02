#pragma once
#include <cstdio>

struct Transaction {
    int id, account, amount;
    long long ts;
    char type;
    char branch[16];
};

// Our own growable array (no std::vector)
class List {
    Transaction* data;
    int count, capacity;
public:
    List() : data(new Transaction[16]), count(0), capacity(16) {}
    ~List() { delete[] data; }
    List(const List&) = delete;
    List& operator=(const List&) = delete;

    void push(const Transaction& t) {
        if (count == capacity) {            // full: double the size
            capacity *= 2;
            Transaction* bigger = new Transaction[capacity];
            for (int i = 0; i < count; i++) bigger[i] = data[i];
            delete[] data;
            data = bigger;
        }
        data[count++] = t;
    }
    void removeAt(int i) { data[i] = data[--count]; }  // move last into the gap
    Transaction& operator[](int i) { return data[i]; }
    int size() const { return count; }
};

// Every structure offers the same operations
class Store {
public:
    virtual ~Store() {}
    virtual void insert(const Transaction& t) = 0;
    virtual Transaction* find(int id) = 0;
    virtual bool remove(int id) = 0;
    virtual void statement(int account, long long from, long long to, List& out) = 0;
};

// Moves the k largest amounts to the front: O(k * n)
inline void topK(List& list, int k) {
    for (int i = 0; i < k && i < list.size(); i++) {
        int best = i;
        for (int j = i + 1; j < list.size(); j++)
            if (list[j].amount > list[best].amount) best = j;
        Transaction temp = list[i];
        list[i] = list[best];
        list[best] = temp;
    }
}

inline int load(const char* path, Store& store, int limit) {
    FILE* f = std::fopen(path, "r");
    if (!f) return 0;
    char header[100];
    if (!std::fgets(header, sizeof header, f)) { std::fclose(f); return 0; }
    Transaction t;
    int n = 0;
    while (n < limit && std::fscanf(f, "%d,%d,%d,%lld,%c,%15s", &t.id, &t.account,
                                    &t.amount, &t.ts, &t.type, t.branch) == 6) {
        store.insert(t);
        n++;
    }
    std::fclose(f);
    return n;
}