#include <cstdio>
#include <random>

int main() {
    const int N = 150000;
    const char* branches[] = {"Islamabad", "Rawalpindi", "Lahore", "Karachi", "Peshawar"};

    std::mt19937 rng(42);  // fixed seed: same data on every run
    std::uniform_int_distribution<int> account(100001, 102000);   // 2000 accounts
    std::uniform_int_distribution<int> amount(100, 500000);       // rupees
    std::uniform_int_distribution<int> second(0, 365 * 86400 - 1);
    std::uniform_int_distribution<int> type(0, 1);
    std::uniform_int_distribution<int> branch(0, 4);

    FILE* out = std::fopen("data/transactions.csv", "w");
    if (!out) { std::puts("Cannot open output file"); return 1; }

    std::fprintf(out, "id,account,amount,timestamp,type,branch\n");
    for (int id = 1; id <= N; id++) {
        long long ts = 1735689600LL + second(rng);  // a time in 2025
        int acc = account(rng);
        int amt = amount(rng);
        char t = type(rng) ? 'C' : 'D';             // credit or debit
        const char* b = branches[branch(rng)];
        std::fprintf(out, "%d,%d,%d,%lld,%c,%s\n", id, acc, amt, ts, t, b);
    }
    std::fclose(out);
    std::puts("Done: data/transactions.csv");
}