#include <chrono>
#include <cstdlib>
#include <new>
#include <random>
#include "array_store.h"
#include "hash_store.h"
#include "avl_store.h"
#include "indexed_store.h"

// Count heap bytes so we can report peak memory
static std::size_t liveBytes = 0, peakBytes = 0;
void* operator new(std::size_t n) {
    void* p = std::malloc(n + 16);
    if (!p) throw std::bad_alloc();
    *static_cast<std::size_t*>(p) = n;
    liveBytes += n;
    if (liveBytes > peakBytes) peakBytes = liveBytes;
    return static_cast<char*>(p) + 16;
}
void operator delete(void* p) noexcept {
    if (!p) return;
    char* real = static_cast<char*>(p) - 16;
    liveBytes -= *reinterpret_cast<std::size_t*>(real);
    std::free(real);
}
void operator delete(void* p, std::size_t) noexcept { operator delete(p); }
void* operator new[](std::size_t n) { return operator new(n); }
void operator delete[](void* p) noexcept { operator delete(p); }
void operator delete[](void* p, std::size_t) noexcept { operator delete(p); }

const long long YEAR_START = 1735689600LL;
const long long WINDOW = 90 * 86400LL;       // 90-day statement

double now() {
    using namespace std::chrono;
    return duration<double, std::milli>(steady_clock::now().time_since_epoch()).count();
}

long long query(Store& s, std::mt19937& rng, bool top) {
    int account = 100001 + rng() % 2000;
    long long from = YEAR_START + rng() % (275 * 86400);
    List out;
    s.statement(account, from, from + WINDOW, out);
    if (!top) return out.size();
    topK(out, 10);
    return out.size() ? out[0].amount : 0;
}

long long findOne(Store& s, int id) {
    Transaction* t = s.find(id);
    return t ? t->amount : 0;
}

int main() {
    List all;
    {
        ArrayStore source;
        load("data/transactions.csv", source, 150000);
        for (int id = 1; id <= 150000; id++) {
            // generator writes IDs in order, so position = id - 1
            Transaction* t = source.find(id);
            if (!t) { std::puts("Dataset missing"); return 1; }
            all.push(*t);
        }
    }

    FILE* csv = std::fopen("benchmarks/results.csv", "w");
    if (!csv) { std::puts("Cannot write CSV"); return 1; }
    std::fprintf(csv, "structure,N,operation,count,total_ms,avg_us,peak_mb\n");

    const char* names[] = {"Array", "Hash", "AVL", "AVL+Index"};
    const int sizes[] = {10000, 25000, 50000, 100000, 150000};

    for (int N : sizes) {
        for (int k = 0; k < 4; k++) {
            std::size_t base = liveBytes;
            peakBytes = liveBytes;
            Store* s = k == 0 ? static_cast<Store*>(new ArrayStore)
                     : k == 1 ? static_cast<Store*>(new HashStore)
                              : k == 2 ? static_cast<Store*>(new AVLStore) : static_cast<Store*>(new IndexedStore);
            std::mt19937 rng(7);             // same workload for every structure
            long long check = 0;
            double mb = 0, start = now();

            auto report = [&](const char* op, int count) {
                double ms = now() - start;
                std::fprintf(csv, "%s,%d,%s,%d,%.3f,%.3f,%.2f\n",
                             names[k], N, op, count, ms, ms * 1000 / count, mb);
                std::printf("%-5s N=%-6d %-9s %10.3f ms\n", names[k], N, op, ms);
                start = now();
            };

            for (int i = 0; i < N; i++) s->insert(all[i]);
            mb = (peakBytes - base) / (1024.0 * 1024.0);
            report("build", N);

            for (int i = 0; i < 1000; i++) check += findOne(*s, 1 + rng() % N);
            report("find", 1000);
            for (int i = 0; i < 200; i++) check += query(*s, rng, false);
            report("statement", 200);
            for (int i = 0; i < 200; i++) check += query(*s, rng, true);
            report("topk", 200);

            Transaction t = all[0];
            for (int i = 0; i < 1000; i++) {
                t = all[i];
                t.id = N + 1 + i;            // new ID
                s->insert(t);
            }
            report("insert", 1000);
            for (int i = 0; i < 1000; i++) check += s->remove(N + 1 + i);
            report("delete", 1000);

            int nextId = N + 5000;
            for (int i = 0; i < 10000; i++) {    // mixed stress test
                int r = rng() % 100;
                if (r < 40) check += findOne(*s, 1 + rng() % N);
                else if (r < 70) check += query(*s, rng, false);
                else if (r < 85) { t = all[rng() % N]; t.id = nextId++; s->insert(t); }
                else check += s->remove(1 + rng() % N);
            }
            report("mixed", 10000);

            std::printf("      checksum %lld\n", check);
            delete s;
        }
    }
    std::fclose(csv);
    std::puts("Saved benchmarks/results.csv");
}