// 快排边界用例集
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

// ── 用户这版（原样复制）─────────────────────────
template <typename T>
T* partition(T* begin, T* end) {
    if (begin == end) return begin;
    T pivot = *begin;
    T* left = begin;
    T* right = end - 1;
    while (left < right) {
        while (left < right && *right > pivot) right--;
        if (left < right) { *left = *right; ++left; }
        while (left < right && *left <= pivot) left++;
        if (left < right) { *right = *left; --right; }
    }
    *left = pivot;
    return left;
}

template <typename T>
void quick_sort(T* begin, T* end) {
    if (begin >= end) return;
    T* p = partition(begin, end);
    quick_sort(begin, p);
    quick_sort(p + 1, end);
}

// ── 测试框架 ────────────────────────────────
static int passed = 0, failed = 0;

void check(const std::string& name, std::vector<int> in) {
    std::vector<int> expect = in;
    std::sort(expect.begin(), expect.end());

    if (!in.empty())
        quick_sort(in.data(), in.data() + in.size());

    if (in == expect) {
        std::cout << "  [ ok ] " << name << '\n';
        ++passed;
    } else {
        std::cout << "  [FAIL] " << name << "\n    得到:   ";
        for (int x : in) std::cout << x << ' ';
        std::cout << "\n    应该是: ";
        for (int x : expect) std::cout << x << ' ';
        std::cout << '\n';
        ++failed;
    }
}

int main() {
    std::cout << "=== 边界用例 ===\n";
    check("空", {});
    check("单元素", {42});
    check("两个已排序", {1, 2});
    check("两个逆序", {2, 1});
    check("三个", {3, 1, 2});
    check("全相等 x4", {5, 5, 5, 5});
    check("全相等 x8", {7, 7, 7, 7, 7, 7, 7, 7});
    check("严格逆序", {9, 8, 7, 6, 5, 4, 3, 2, 1});
    check("已排序", {1, 2, 3, 4, 5, 6, 7, 8, 9});
    check("首元素最小", {0, 9, 8, 7, 6, 5});
    check("首元素最大", {100, 9, 8, 7, 6, 5});
    check("两个值交替", {1, 2, 1, 2, 1, 2, 1, 2});
    check("负数", {-5, 3, -1, 0, -9, 7});
    check("含重复且乱序", {2, 5, 4, 1, 6, 5, 1, 4});

    std::cout << "=== 随机 200 组（每组 1-30 个元素，值域 0-9）===\n";
    int rand_fail = 0;
    std::srand(12345);
    for (int t = 0; t < 200; ++t) {
        int n = 1 + std::rand() % 30;
        std::vector<int> v(n);
        for (auto& x : v) x = std::rand() % 10;
        std::vector<int> expect = v;
        std::sort(expect.begin(), expect.end());
        quick_sort(v.data(), v.data() + v.size());
        if (v != expect) {
            ++rand_fail;
            if (rand_fail <= 3) {
                std::cout << "  [FAIL] 第 " << t << " 组, n=" << n << "\n    输入:   ";
                for (int x : std::rand() % 2 ? v : expect) std::cout << x << ' ';
                std::cout << '\n';
            }
        }
    }
    std::cout << (rand_fail == 0 ? "  [ ok ] 200 组全过\n"
                                 : "  [FAIL] " + std::to_string(rand_fail) + " 组失败\n");

    std::cout << "\n合计: 通过 " << passed << " / 失败 " << failed
              << " / 随机失败 " << rand_fail << '\n';
    return (failed + rand_fail) ? 1 : 0;
}
