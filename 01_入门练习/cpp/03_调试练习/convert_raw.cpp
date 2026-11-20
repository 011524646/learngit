// 不设任何保护，看老师原版在真实内存上会干什么
#include <cstdio>
#include <cstdlib>

void convert(int A[], int n) {
    int i = 0, j = n - 1;
    while (i < j) {
        while (A[i] % 2 != 0) i++;
        while (A[j] % 2 == 0) j--;
        if (i < j) { int t = A[i]; A[i] = A[j]; A[j] = t; }
    }
}

int main() {
    // 前后各留一格"护栏"，看它有没有被读/写
    const int GUARD = 0x5EED;
    int raw[6] = {GUARD, 2, 4, 6, 8, GUARD};   // 逻辑数组是 raw+1，n=4
    int* A = raw + 1;
    int n = 4;

    printf("调用前: guard[前]=%d  guard[后]=%d\n", raw[0], raw[5]);
    fflush(stdout);

    printf("进入 convert（全偶数，无保护）...\n");
    fflush(stdout);

    convert(A, n);

    printf("居然返回了?! guard[前]=%d  guard[后]=%d\n", raw[0], raw[5]);
    for (int k = 0; k < n; ++k) printf("  A[%d]=%d\n", k, A[k]);
    return 0;
}
