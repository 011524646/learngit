#include <cstdio>
#include <cstddef>

// 计数类型：用存活对象数看内存泄漏
struct Counted {
    static int alive;
    int v;
    Counted() : v(0) { ++alive; }
    Counted(const Counted& o) : v(o.v) { ++alive; }
    Counted& operator=(const Counted& o) { v = o.v; return *this; }
    ~Counted() { --alive; }
};
int Counted::alive = 0;

#include "vector.cpp"     // ← 你的文件，原样包含

template <typename A>
void check(const char* tag, const A& a) {
    long sd = (long)(a.start - a.data);
    long ed = (long)(a.end - a.data);
    bool ok = (sd == 0) && (ed == (long)a.size);
    printf("  %-20s size=%2zu cap=%2zu | start-data=%ld | end-data=%ld | %s\n",
           tag, a.size, a.capacity, sd, ed, ok ? "OK" : "❌ 不变量破了");
}

int main() {
    setvbuf(stdout, nullptr, _IONBF, 0);

    printf("=== int：不变量 start==data && end-data==size ===\n");
    Array<int> a;
    check("无参构造", a);
    for (int i = 0; i < 5; i++) a.insert(i * 10);
    check("5 次 insert 后", a);
    a.pop(); a.pop();
    check("2 次 pop 后", a);

    Array<int> b(a);
    check("拷贝构造 b(a)", b);

    Array<int> c;
    c = a;
    check("赋值 c = a", c);
    c = c;
    check("自赋值 c = c", c);

    printf("\n=== Counted：内存泄漏 ===\n");
    {
        Array<Counted> x(2), y(4);
        printf("  建好 x(2) y(4)        存活 = %d\n", Counted::alive);
        x = y;
        printf("  x = y 之后            存活 = %d   (旧 buffer 释放了吗?)\n", Counted::alive);
    }
    printf("  离开作用域后          存活 = %d   (正确应为 0)\n", Counted::alive);

    printf("\n=== 空数组 pop ===\n");
    Array<int> d;
    d.pop();
    printf("  空数组 pop 后 size = %zu   (没崩 -> OK)\n", d.size);
    return 0;
}
