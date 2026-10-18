// 你的 partition 原样跑一遍，每轮打印 left/right，看它在哪卡住
#include <iostream>
#include <vector>

template <typename T>
T* partition(T* begin, T* end) {
    T* pivot = end;
    T* left = begin;
    T* right = end - 1;
    int round = 0;
    while (left < right) {
        if (++round > 12) {
            std::cout << "  *** 超过 12 轮，判定卡死。"
                      << " left=" << (left - begin)
                      << " right=" << (right - begin)
                      << " *left=" << *left << " *right=" << *right << '\n';
            break;
        }
        std::cout << "  轮" << round
                  << ": left=" << (left - begin) << "(*" << *left << ")"
                  << " right=" << (right - begin) << "(*" << *right << ")"
                  << " pivot=" << *pivot << '\n';
        if (*left > *pivot && *right < *pivot) {
            std::swap(*left, *right);
            left++; right--;
            std::cout << "    -> 交换\n";
        } else {
            if (*left < *pivot) { left++; std::cout << "    -> left++\n"; }
            if (*right > *pivot) { right--; std::cout << "    -> right--\n"; }
            if (!(*left < *pivot) && !(*right > *pivot) && !(*left > *pivot && *right < *pivot))
                std::cout << "    -> *** 两个 if 都没触发，指针不动 ***\n";
        }
    }
    std::swap(*left, *pivot);
    return left;
}

int main() {
    std::vector<int> v{3, 1, 3, 54, 1, 5, 1, 3, 5, 1, 2, 5, 9, 1, 21};
    std::cout << "输入: ";
    for (int x : v) std::cout << x << ' ';
    std::cout << "\n\n";
    partition(v.data(), v.data() + v.size() - 1);
    std::cout << "\n分区后: ";
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';
}
