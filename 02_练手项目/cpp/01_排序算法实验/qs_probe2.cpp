// 逐层跟踪 quick_sort，看它怎么爆栈
#include <iostream>
#include <vector>
#include <string>

static int depth = 0;

template <typename T>
T* partition(T* begin, T* end) {
    T pivot = *end;
    T* left = begin;
    T* right = end - 1;
    while (left <= right) {
        while (left <= right && *left < pivot) left++;
        while (left <= right && *right > pivot) right--;
        if (left < right) {
            std::swap(*left, *right);
            left++; right--;
        }
    }
    std::swap(*left, *end);
    return left;
}

template <typename T>
void quick_sort(T* begin, T* end, const T* base, size_t n) {
    if (depth > 25) {
        std::cout << std::string(depth, '.') << "!! 超过 25 层，停\n";
        return;
    }
    if (begin >= end) return;

    if (begin < base || end >= base + n || end < begin) {
        std::cout << std::string(depth, '.')
                  << "!! 越界区间 begin=" << (begin - base)
                  << " end=" << (end - base) << '\n';
        return;
    }

    int d = depth++;
    T* p = partition(begin, end);
    std::cout << std::string(d, '.')
              << "[" << (begin - base) << "," << (end - base) << "]"
              << " -> p=" << (p - base) << " (pivot=" << *p << ")\n";
    quick_sort(begin, p, base, n);
    quick_sort(p + 1, end, base, n);
    depth = d;
}

int main() {
    std::vector<int> v{3, 1, 3, 54, 1, 5, 1, 3, 5, 1, 2, 5, 9, 1, 21};
    std::cout << "n=" << v.size() << "\n";
    quick_sort(v.data(), v.data() + v.size() - 1, v.data(), v.size());
}
