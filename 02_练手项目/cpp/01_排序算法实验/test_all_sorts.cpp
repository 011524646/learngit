// 三件套统一验收：直接 include 你的 sort.cpp，不复制代码（避免走样）
#define main sort_demo_main
#include "sort.cpp"
#undef main

#include <algorithm>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

using SortFn = void (*)(int*, int*);

static int g_pass = 0, g_fail = 0;

static void check(const std::string& sort_name, const std::string& case_name,
                  std::vector<int> in, SortFn f) {
    std::vector<int> expect = in;
    std::sort(expect.begin(), expect.end());

    if (!in.empty()) f(in.data(), in.data() + in.size());

    if (in == expect) {
        ++g_pass;
    } else {
        ++g_fail;
        std::cout << "  [FAIL] " << sort_name << " / " << case_name << "\n    得到:   ";
        for (int x : in) std::cout << x << ' ';
        std::cout << "\n    应该是: ";
        for (int x : expect) std::cout << x << ' ';
        std::cout << '\n';
    }
}

static void suite(const std::string& name, SortFn f) {
    std::cout << "=== " << name << " ===\n";

    int before = g_fail;

    check(name, "空", {}, f);
    check(name, "单元素", {42}, f);
    check(name, "两个已排序", {1, 2}, f);
    check(name, "两个逆序", {2, 1}, f);
    check(name, "三个", {3, 1, 2}, f);
    check(name, "全相等 x4", {5, 5, 5, 5}, f);
    check(name, "全相等 x8", {7, 7, 7, 7, 7, 7, 7, 7}, f);
    check(name, "全相等 x17", std::vector<int>(17, 3), f);
    check(name, "严格逆序", {9, 8, 7, 6, 5, 4, 3, 2, 1}, f);
    check(name, "已排序", {1, 2, 3, 4, 5, 6, 7, 8, 9}, f);
    check(name, "首元素最小", {0, 9, 8, 7, 6, 5}, f);
    check(name, "首元素最大", {100, 9, 8, 7, 6, 5}, f);
    check(name, "末元素最大", {1, 5, 3, 9}, f);
    check(name, "末元素最小", {5, 3, 9, 0}, f);
    check(name, "负数", {-5, 3, -1, 0, -9, 7}, f);
    check(name, "重复乱序", {2, 5, 4, 1, 6, 5, 1, 4}, f);
    check(name, "你原来的用例", {3, 1, 3, 54, 1, 5, 1, 3, 5, 1, 2, 5, 9, 1, 21}, f);
    check(name, "17 个乱序", {16, 3, 9, 1, 14, 7, 12, 5, 10, 2, 15, 8, 13, 6, 11, 4, 17}, f);
    check(name, "两个值交替", {1, 2, 1, 2, 1, 2, 1, 2}, f);

    // 随机 500 组
    std::srand(20261018);
    int rand_fail = 0;
    for (int t = 0; t < 500; ++t) {
        int n = 1 + std::rand() % 40;
        std::vector<int> v(n);
        for (auto& x : v) x = std::rand() % 9;   // 小值域 → 大量重复
        std::vector<int> expect = v;
        std::sort(expect.begin(), expect.end());
        f(v.data(), v.data() + v.size());
        if (v != expect) ++rand_fail;
    }

    std::cout << "  边界 19 条: " << (g_fail == before ? "全过" : "有失败")
              << "  |  随机 500 组: " << (rand_fail ? "失败 " + std::to_string(rand_fail) : "全过")
              << '\n';
    g_fail += rand_fail;
}

int main() {
    suite("insertion_sort", insertion_sort<int>);
    suite("quick_sort", quick_sort<int>);
    suite("heap_sort", heap_sort<int>);

    std::cout << "\n===============================\n";
    std::cout << "合计: 通过 " << g_pass << " / 失败 " << g_fail << '\n';
    return g_fail ? 1 : 0;
}
