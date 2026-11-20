// 镜像版：pivot 取最后一个，先扫左边
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

template <typename T>
T* partition(T* begin, T* end) {
    T pivot = *(end - 1);
    T* left = begin;
    T* right = end - 1;
    while (left < right) {
        while (left < right && *left <= pivot) ++left;
        if (left < right) { *right = *left; --right; }
        while (left < right && *right > pivot) --right;
        if (left < right) { *left = *right; ++left; }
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

int passed = 0, failed = 0;

void check(const std::string& name, std::vector<int> in) {
    std::vector<int> expect = in;
    std::sort(expect.begin(), expect.end());
    if (!in.empty()) quick_sort(in.data(), in.data() + in.size());
    if (in == expect) { std::cout << "  [ ok ] " << name << '\n'; ++passed; }
    else {
        std::cout << "  [FAIL] " << name << "\n    得到:   ";
        for (int x : in) std::cout << x << ' ';
        std::cout << "\n    应该是: ";
        for (int x : expect) std::cout << x << ' ';
        std::cout << '\n';
        ++failed;
    }
}

int main() {
    check("空", {});
    check("单元素", {42});
    check("两个已排序", {1, 2});
    check("两个逆序", {2, 1});
    check("全相等 x5", {5, 5, 5, 5, 5});
    check("严格逆序", {9, 8, 7, 6, 5, 4, 3, 2, 1});
    check("已排序", {1, 2, 3, 4, 5, 6, 7, 8, 9});
    check("末元素最大", {1, 5, 3, 9});
    check("末元素最小", {5, 3, 9, 0});
    check("负数", {-5, 3, -1, 0, -9, 7});
    check("重复乱序", {2, 5, 4, 1, 6, 5, 1, 4});
    check("你原来的用例", {3, 1, 3, 54, 1, 5, 1, 3, 5, 1, 2, 5, 9, 1, 21});

    int rf = 0;
    std::srand(999);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + std::rand() % 30;
        std::vector<int> v(n);
        for (auto& x : v) x = std::rand() % 8;
        std::vector<int> expect = v;
        std::sort(expect.begin(), expect.end());
        quick_sort(v.data(), v.data() + v.size());
        if (v != expect) ++rf;
    }
    std::cout << "  随机 300 组: " << (rf ? "失败 " + std::to_string(rf) : "全过") << '\n';

    std::cout << "合计: 通过 " << passed << " / 失败 " << failed << " / 随机失败 " << rf << '\n';
    return (failed + rf) ? 1 : 0;
}
