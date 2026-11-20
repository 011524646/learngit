#define main sort_demo_main
#include "sort.cpp"
#undef main

#include <random>
#include <chrono>
#include <cstdio>
#include <vector>

// ---------- 带计数器的元素类型 ----------
struct Cnt {
    int v;
    static long long cmp;
    bool operator<(const Cnt& o) const { ++cmp; return v < o.v; }
    bool operator>(const Cnt& o) const { ++cmp; return v > o.v; }
    bool operator<=(const Cnt& o) const { ++cmp; return v <= o.v; }
};
long long Cnt::cmp = 0;

// ---------- 可调阈值的 introsort（不动 sort.cpp） ----------
template <typename T>
void is_loop(T* b, T* e, int depth, int th) {
    if (e - b <= th) return;
    if (depth == 0) { heap_sort(b, e); return; }
    T* p = partition(b, e);
    is_loop(b, p, depth - 1, th);
    is_loop(p + 1, e, depth - 1, th);
}

template <typename T>
void intro_th(T* b, T* e, int th) {
    if (e - b < 2) return;
    int depth = 2 * std::__lg(e - b);
    is_loop(b, e, depth, th);
    insertion_sort(b, e);
}

static std::mt19937 rng(20261022u);

int main() {
    // ================= 实验 1：比较次数交叉点 =================
    printf("=== exp1: comparisons (avg of 400 random trials) ===\n");
    printf("%6s %12s %12s %8s\n", "n", "insertion", "quicksort", "ins/qs");
    const int NS[] = {4, 8, 12, 16, 20, 24, 28, 32, 48, 64, 96, 128};
    for (int n : NS) {
        long long s_ins = 0, s_qs = 0;
        const int T = 400;
        for (int t = 0; t < T; ++t) {
            std::vector<int> base(n);
            for (auto& x : base) x = (int)(rng() & 0x7fffffff);

            std::vector<Cnt> a(n), b(n);
            for (int i = 0; i < n; ++i) a[i].v = b[i].v = base[i];

            Cnt::cmp = 0;
            insertion_sort(a.data(), a.data() + n);
            s_ins += Cnt::cmp;

            Cnt::cmp = 0;
            quick_sort(b.data(), b.data() + n);
            s_qs += Cnt::cmp;
        }
        printf("%6d %12.1f %12.1f %8.2f\n",
               n, (double)s_ins / T, (double)s_qs / T, (double)s_ins / (double)s_qs);
    }

    // ================= 实验 2：阈值扫描（时间） =================
    printf("\n=== exp2: threshold sweep, n=1000000, random ===\n");
    printf("%6s %12s\n", "th", "ms (best of 5)");
    const int TH[] = {4, 8, 12, 16, 24, 32, 48, 64};
    const int N2 = 1000000;
    std::vector<int> base(N2);
    for (auto& x : base) x = (int)(rng() & 0x7fffffff);

    for (int th : TH) {
        std::vector<int> work;
        double best = 1e18;
        for (int r = 0; r < 5; ++r) {
            work = base;
            auto t0 = std::chrono::steady_clock::now();
            intro_th(work.data(), work.data() + N2, th);
            auto t1 = std::chrono::steady_clock::now();
            double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
            if (ms < best) best = ms;
        }
        printf("%6d %12.2f\n", th, best);
    }
    return 0;
}
