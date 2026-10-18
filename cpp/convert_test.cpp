// 数电/数据结构课上那个 Convert：奇偶分离
// 四个版本对比：老师原版 / 只加边界 / 只改 <= / 都改
#include <iostream>
#include <vector>

static bool safe_mode = false;   // true = 不真读越界内存，只记一笔
static int oob = 0;              // 越界访问计数
static long g_steps = 0;         // 全局步数（每次 read 都算一步）
static bool g_runaway = false;   // 失控标志
static long STEP_CAP = 5000;     // 超过这个步数就认定失控（正常 n<=9，几十步足够）

int read(const int* A, int n, int idx) {
    if (++g_steps > STEP_CAP) { g_runaway = true; return 0; }
    if (idx < 0 || idx >= n) {
        ++oob;
        if (safe_mode) return 0;       // 不真访问越界内存，避免段错误
    }
    return A[idx];
}

// ① 老师原版（下标访问换成 read()，只为了能计数）
void convert_slides(int A[], int n) {
    int i = 0, j = n - 1;
    while (i < j && !g_runaway) {
        while (read(A, n, i) % 2 != 0 && !g_runaway) i++;
        while (read(A, n, j) % 2 == 0 && !g_runaway) j--;
        if (g_runaway) return;
        if (i < j) std::swap(A[i], A[j]);
        else break;
    }
}

// ② 只加边界保护
void convert_guard(int A[], int n) {
    int i = 0, j = n - 1;
    while (i < j) {
        while (i < n && read(A, n, i) % 2 != 0) i++;
        while (j >= 0 && read(A, n, j) % 2 == 0) j--;
        if (i < j) std::swap(A[i], A[j]);
    }
}

// ③ 只改 <=
void convert_le(int A[], int n) {
    int i = 0, j = n - 1;
    while (i < j && !g_runaway) {
        while (read(A, n, i) % 2 != 0 && !g_runaway) i++;
        while (read(A, n, j) % 2 == 0 && !g_runaway) j--;
        if (g_runaway) return;
        if (i <= j) std::swap(A[i], A[j]);
        else break;
    }
}

// ④ 两个都改
void convert_fixed(int A[], int n) {
    int i = 0, j = n - 1;
    while (i < j) {
        while (i < n && read(A, n, i) % 2 != 0) i++;
        while (j >= 0 && read(A, n, j) % 2 == 0) j--;
        if (i <= j) std::swap(A[i], A[j]);
    }
}

// 检查：奇数全在前、偶数全在后
bool ok(const std::vector<int>& v) {
    bool seen_even = false;
    for (int x : v) {
        if (x % 2 == 0) seen_even = true;
        else if (seen_even) return false;   // 奇数出现在偶数后面 -> 不合格
    }
    return true;
}

void show(const char* tag, const std::vector<int>& v) {
    std::cout << "  " << tag << ": ";
    for (int x : v) std::cout << x << ' ';
    std::cout << (ok(v) ? "  [合格]" : "  [不合格!]") << '\n';
}

void run(const char* name, void (*f)(int*, int), const std::vector<int>& in) {
    std::vector<int> v = in;
    oob = 0;
    g_steps = 0;
    g_runaway = false;
    std::cout << "【" << name << "】输入: ";
    for (int x : in) std::cout << x << ' ';
    std::cout << "  (n=" << in.size() << ")\n";
    f(v.data(), v.size());
    std::cout << "  越界访问次数: " << oob;
    if (g_runaway) std::cout << "   *** 循环失控（步数超过 " << STEP_CAP << "），被迫中止 ***";
    std::cout << '\n';
    show("结果", v);
    std::cout << '\n';
}

int main() {
    safe_mode = true;
    struct Case { const char* tag; std::vector<int> data; };
    std::vector<Case> cases = {
        {"全奇数",    {1, 3, 5, 7, 9}},
        {"全偶数",    {2, 4, 6, 8}},
        {"单元素奇数", {1}},
        {"单元素偶数", {2}},
        {"空",        {}},
        {"正常混合",  {3, 4, 2, 7, 5, 1}},
    };

    for (auto& c : cases) {
        std::cout << "==============================\n";
        std::cout << "用例: " << c.tag << '\n';
        std::cout << "------------------------------\n";
        run("① 老师原版", convert_slides, c.data);
        run("② 只加边界", convert_guard, c.data);
        run("③ 只改 <=", convert_le, c.data);
        run("④ 都改", convert_fixed, c.data);
    }
}
