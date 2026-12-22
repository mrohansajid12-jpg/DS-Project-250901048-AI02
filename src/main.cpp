#include <chrono>
#include <cstdlib>
#include <iostream>
#include "indexed_store.h"
#include "array_store.h"

int ask(const char* prompt, int lo, int hi) {
    int v;
    while (true) {
        std::printf("%s: ", prompt);
        if (std::cin >> v && v >= lo && v <= hi) return v;
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(1000, '\n');
        std::puts("Invalid input");
    }
}

long long askDate() {                       // a day in 2025
    const int len[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    int m = ask("  month", 1, 12);
    int d = ask("  day", 1, len[m - 1]);
    for (int i = 0; i < m - 1; i++) d += len[i];
    return 1735689600LL + (d - 1) * 86400LL;
}

double nowUs() {
    using namespace std::chrono;
    return duration<double, std::micro>(steady_clock::now().time_since_epoch()).count();
}

int main() {
    std::setvbuf(stdout, nullptr, _IONBF, 0);   // show prompts immediately
    ArrayStore array; HashStore hash; AVLStore avl; IndexedStore indexed;
    Store* stores[] = {&array, &hash, &avl, &indexed};
    const char* names[] = {"Array", "Hash", "AVL", "AVL+Index"};

    int N = ask("Records to load (1-150000)", 1, 150000);
    for (Store* s : stores)
        if (!load("data/transactions.csv", *s, N)) { std::puts("Dataset missing"); return 1; }

    while (true) {
        std::puts("\n1 Find  2 Statement/Top-K  3 Insert  4 Delete  5 Stats  6 Benchmark  0 Exit");
        int c = ask("Choice", 0, 6);
        if (c == 0) break;
        if (c == 1) {
            int id = ask("ID", 1, 100000000);
            for (int i = 0; i < 4; i++) {
                double start = nowUs();
                Transaction* t = stores[i]->find(id);
                double us = nowUs() - start;
                if (t) std::printf("%-9s account %d, Rs %d (%.1f us)\n", names[i], t->account, t->amount, us);
                else std::printf("%-9s not found (%.1f us)\n", names[i], us);
            }
        } else if (c == 2) {
            int account = ask("Account (100001-102000)", 1, 100000000);
            std::puts("From:"); long long from = askDate();
            std::puts("To:");   long long to = askDate() + 86399;   // end of day
            int k = ask("Show top K", 1, 100);
            for (int i = 0; i < 4; i++) {
                List out;
                double start = nowUs();
                stores[i]->statement(account, from, to, out);
                double us = nowUs() - start;
                std::printf("%-9s %d rows (%.1f us)\n", names[i], out.size(), us);
                if (i == 3) {
                    topK(out, k);
                    for (int j = 0; j < k && j < out.size(); j++)
                        std::printf("  ID %d  Rs %d  %c  %s\n", out[j].id, out[j].amount, out[j].type, out[j].branch);
                }
            }
        } else if (c == 3) {
            Transaction t{};
            t.id = ask("New ID", 1, 100000000);
            if (indexed.find(t.id)) { std::puts("Duplicate ID, rejected"); continue; }
            t.account = ask("Account", 1, 100000000);
            t.amount = ask("Amount", 1, 100000000);
            t.ts = askDate();
            t.type = ask("1 Debit, 2 Credit", 1, 2) == 1 ? 'D' : 'C';
            std::snprintf(t.branch, sizeof t.branch, "Islamabad");
            for (Store* s : stores) s->insert(t);
            std::puts("Inserted into all four");
        } else if (c == 4) {
            int id = ask("ID", 1, 100000000);
            for (int i = 0; i < 4; i++)
                std::printf("%-9s %s\n", names[i], stores[i]->remove(id) ? "deleted" : "not found");
        } else if (c == 5) {
            std::printf("AVL height %d, rotations %lld, hash collisions %lld\n",
                        avl.height(), avl.rotations, hash.collisions);
        } else {
            std::system("benchmark.exe");
        }
    }
}