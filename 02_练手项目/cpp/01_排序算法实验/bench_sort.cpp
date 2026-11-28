#define main sort_demo_main
#include "sort.cpp"
#undef main

#include <random>
#include <chrono>
#include <cstdio>
#include <vector>
#include <algorithm>

static std::mt19937 rng(20261020u);

static std::vector<int> gen(int n, int pat) {
    std::vector<int> v(n);
    switch (pat) {
    case 0: { std::uniform_int_distribution<int> d(0, 1 << 30); for (auto &x : v) x = d(rng); break; }
    case 1: { std::uniform_int_distribution<int> d(0, 9);      for (auto &x : v) x = d(rng); break; }
    case 2: std::fill(v.begin(), v.end(), 7); break;
    case 3: for (int i = 0; i < n; ++i) v[i] = i; break;
    case 4: for (int i = 0; i < n; ++i) v[i] = n - 1 - i; break;
    }
    return v;
}
static const char* PNAME[] = {"random", "few-unique", "all-equal", "sorted", "reversed"};

// 比较次数计数器：不改变排序代码，只是换元素类型
struct Cnt {
    int v;
    static long long cmp;
    bool operator<(const Cnt& o) const { ++cmp; return v < o.v; }
    bool operator>(const Cnt& o) const { ++cmp; return v > o.v; }
    bool operator<=(const Cnt& o) const { ++cmp; return v <= o.v; }
};
long long Cnt::cmp = 0;

template <class F>
static double bench_ms(F f, int reps = 5) {
    double best = 1e18;
    for (int r = 0; r < reps; ++r) {
        auto t0 = std::chrono::steady_clock::now();
        f();
        auto t1 = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        if (ms < best) best = ms;
    }
    return best;
}

int main() {
    const int NS[] = {10000, 100000, 1000000};
    int fails = 0;

    printf("%-11s %9s %12s %12s %8s %14s %14s %7s\n",
           "pattern", "n", "mine(ms)", "std(ms)", "ratio", "mine_cmp", "std_cmp", "cmp_x");
    printf("--------------------------------------------------------------------------------------------\n");

    for (int pat = 0; pat < 5; ++pat) {
        for (int n : NS) {
            auto base = gen(n, pat);

            // ---- time ----
            std::vector<int> work;
            double t_mine = bench_ms([&] {
                work = base;
                intro_sort(work.data(), work.data() + work.size());
            });
            if (!std::is_sorted(work.begin(), work.end())) { printf("MINE UNSORTED!\n"); ++fails; }

            double t_std = bench_ms([&] {
                work = base;
                std::sort(work.begin(), work.end());
            });

            // ---- comparisons ----
            std::vector<Cnt> c1(n);
            for (int i = 0; i < n; ++i) c1[i].v = base[i];
            Cnt::cmp = 0;
            intro_sort(c1.data(), c1.data() + c1.size());
            long long cmp_mine = Cnt::cmp;

            std::vector<Cnt> c2(n);
            for (int i = 0; i < n; ++i) c2[i].v = base[i];
            Cnt::cmp = 0;
            std::sort(c2.begin(), c2.end());
            long long cmp_std = Cnt::cmp;

            printf("%-11s %9d %12.2f %12.2f %8.2f %14lld %14lld %7.2f\n",
                   PNAME[pat], n, t_mine, t_std, t_mine / t_std,
                   cmp_mine, cmp_std, (double)cmp_mine / (double)cmp_std);
        }
        printf("\n");
    }
    printf("ratio = mine/std (>1 means mine is slower)\n");
    return fails;
}
