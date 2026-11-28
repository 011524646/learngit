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
    case 0: { std::uniform_int_distribution<int> d(-1000, 1000); for (auto &x : v) x = d(rng); break; }
    case 1: { std::uniform_int_distribution<int> d(0, 3);        for (auto &x : v) x = d(rng); break; }
    case 2: std::fill(v.begin(), v.end(), 7); break;
    case 3: for (int i = 0; i < n; ++i) v[i] = i; break;
    case 4: for (int i = 0; i < n; ++i) v[i] = n - 1 - i; break;
    }
    return v;
}

static const char* PNAME[] = {"random", "few-unique", "all-equal", "sorted", "reversed"};

int main() {
    int fails = 0, total = 0;

    // ---------- 1. boundary n around the threshold 16 ----------
    printf("=== boundary cases ===\n");
    const int NB[] = {0, 1, 2, 3, 15, 16, 17, 18, 31, 32, 33, 63, 100};
    for (int n : NB) {
        for (int pat = 0; pat < 5; ++pat) {
            auto v = gen(n, pat);
            auto want = v;
            std::sort(want.begin(), want.end());
            intro_sort(v.data(), v.data() + v.size());
            ++total;
            if (v != want) {
                ++fails;
                printf("FAIL  n=%d  pat=%s\n", n, PNAME[pat]);
            }
        }
    }
    printf("  %d cases, %d fail\n", total, fails);

    // ---------- 2. n = 1000, all patterns ----------
    printf("=== n=1000 ===\n");
    for (int pat = 0; pat < 5; ++pat) {
        auto v = gen(1000, pat);
        auto want = v;
        std::sort(want.begin(), want.end());
        auto t0 = std::chrono::steady_clock::now();
        intro_sort(v.data(), v.data() + v.size());
        auto t1 = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        ++total;
        bool ok = (v == want);
        if (!ok) ++fails;
        printf("  %-11s %s  %.3f ms\n", PNAME[pat], ok ? "OK  " : "FAIL", ms);
    }

    // ---------- 3. n = 100000, sorted: the depth-limit fallback test ----------
    printf("=== n=100000 (fallback test) ===\n");
    for (int pat : {3, 4, 2, 0}) {
        auto v = gen(100000, pat);
        auto want = v;
        std::sort(want.begin(), want.end());
        auto t0 = std::chrono::steady_clock::now();
        intro_sort(v.data(), v.data() + v.size());
        auto t1 = std::chrono::steady_clock::now();
        double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
        ++total;
        bool ok = (v == want);
        if (!ok) ++fails;
        printf("  %-11s %s  %8.2f ms\n", PNAME[pat], ok ? "OK  " : "FAIL", ms);
    }

    printf("\n%d / %d passed, %d failed\n", total - fails, total, fails);
    return fails ? 1 : 0;
}
