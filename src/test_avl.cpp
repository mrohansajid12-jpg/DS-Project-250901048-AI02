#include "avl_store.h"

int main() {
    AVLStore store;
    std::printf("Loaded %d\n", load("data/transactions.csv", store, 150000));

    Transaction* t = store.find(1);
    if (t) std::printf("ID 1: account %d, amount %d\n", t->account, t->amount);
    std::printf("Missing ID found? %s\n", store.find(-5) ? "yes" : "no");

    List result;
    store.statement(101594, 1735689600LL, 1767225599LL, result);  // all of 2025
    std::printf("Statement rows: %d\n", result.size());
    topK(result, 3);
    for (int i = 0; i < 3 && i < result.size(); i++)
        std::printf("Top %d: %d\n", i + 1, result[i].amount);

    std::printf("Removed: %d\n", store.remove(1));
    std::printf("Removed again: %d\n", store.remove(1));
    std::printf("Rotations: %lld, height: %d\n", store.rotations, store.height());
}