// 给分区加边界检查，看它返回的位置有没有越界
#include <iostream>
#include <vector>

template <typename T>
T* partition(T* begin, T* end) {
    T pivot = *end;
    T* left = begin;
    T* right = end - 1;
    while (left < right) {
        if (*left <= pivot) {
            left++;
        } else if (*right >= pivot) {
            right--;
        } else {
            std::swap(*left, *right);
            left++;
            right--;
        }
    }
    std::swap(*left, *end);
    return left;
}

template <typename T>
void quick_sort(T* begin, T* end, int depth, const T* base, size_t n) {
    if (depth > 30) { std::cout << "!! 递归超过 30 层\n"; return; }
    if (begin >= end) return;

    // 检查传入区间是否越界
    if (begin < base || end >= base + n) {
        std::cout << "!! 区间越界: begin=" << (begin - base)
                  << " end=" << (end - base) << " n=" << n
                  << " (depth=" << depth << ")\n";
        return;
    }

    T* p = partition(begin, end);

    // 检查返回的 pivot 位置
    if (p < begin || p > end) {
        std::cout << "!! pivot 越界: p=" << (p - base)
                  << " 区间=[" << (begin - base) << "," << (end - base) << "]\n";
        return;
    }

    std::cout << std::string(depth * 2, ' ')
              << "区间[" << (begin - base) << "," << (end - base) << "]"
              << " p=" << (p - base)
              << " pivot值=" << *p << '\n';

    quick_sort(begin, p, depth + 1, base, n);
    quick_sort(p + 1, end, depth + 1, base, n);
}

int main() {
    std::vector<int> v{3, 1, 3, 54, 1, 5, 1, 3, 5, 1, 2, 5, 9, 1, 21};
    std::cout << "n=" << v.size() << "\n\n";
    quick_sort(v.data(), v.data() + v.size() - 1, 0, v.data(), v.size());
    std::cout << "\n结果: ";
    for (int x : v) std::cout << x << ' ';
    std::cout << '\n';
}
