// insertion_sort 对答案：用 assert 代替肉眼看输出
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

// 你写的版本（原样抄一遍）
template <typename T>
void insertion_sort(T* begin, T* end) {
    T* key = begin + 1;
    while (key <= end) {          // <-- 嫌疑 1
        T* cur = key;
        T temp = *key;
        while (temp < *(cur - 1) && cur > begin) {   // <-- 嫌疑 2
            *cur = *(cur - 1);
            cur--;
        }
        *cur = temp;
        key++;
    }
}

// 只改这两处
template <typename T>
void insertion_sort_fixed(T* begin, T* end) {
    T* key = begin + 1;
    while (key < end) {
        T* cur = key;
        T temp = *key;
        while (cur > begin && temp < *(cur - 1)) {
            *cur = *(cur - 1);
            cur--;
        }
        *cur = temp;
        key++;
    }
}

void check(const char* name, const std::vector<int>& in, bool use_fixed) {
    std::vector<int> v = in;
    std::vector<int> expect = in;
    std::sort(expect.begin(), expect.end());

    if (use_fixed)
        insertion_sort_fixed(v.data(), v.data() + v.size());
    else
        insertion_sort(v.data(), v.data() + v.size());

    if (v != expect) {
        std::cout << "[FAIL] " << name << "\n  得到:   ";
        for (int x : v) std::cout << x << ' ';
        std::cout << "\n  应该是: ";
        for (int x : expect) std::cout << x << ' ';
        std::cout << '\n';
        return;
    }
    std::cout << "[ ok ] " << name << '\n';
}

int main() {
    std::vector<std::pair<const char*, std::vector<int>>> cases = {
        {"普通乱序", {2, 5, 4, 1, 6, 5, 1, 4}},
        {"全是同一个值", {7, 7, 7, 7, 7}},
        {"严格逆序", {9, 8, 7, 6, 5, 4, 3, 2, 1}},
        {"首元素最小", {0, 9, 8, 7, 6, 5}},
        {"单个元素", {42}},
        {"末尾比前面都小(逼内层退到 begin)", {0, 5, 4, 3, 2, -1}},
        {"严格逆序且末位最小", {5, 4, 3, 2, 1, 0, -1}},
    };

    for (auto& c : cases) check(c.first, c.second, true);

    std::cout << "\n--- 换成你的版本重跑同样用例 ---\n";
    for (auto& c : cases) check(c.first, c.second, false);
}
