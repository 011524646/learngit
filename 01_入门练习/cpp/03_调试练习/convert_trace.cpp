// 加逐步跟踪，看清 i / j 到底走到哪
#include <cstdio>

void convert_traced(int A[], int n) {
    int i = 0, j = n - 1;
    int round = 0;
    while (i < j) {
        printf("  轮%d: 进入时 i=%d j=%d\n", ++round, i, j);
        while (A[i] % 2 != 0) { printf("    i: A[%d]=%d 是奇数 -> i++\n", i, A[i]); i++; }
        printf("    i 停: A[%d]=%d\n", i, A[i]);
        while (A[j] % 2 == 0) { printf("    j: A[%d]=%d 是偶数 -> j--\n", j, A[j]); j--; }
        printf("    j 停: A[%d]=%d\n", j, A[j]);
        if (i < j) { int t = A[i]; A[i] = A[j]; A[j] = t; printf("    交换 A[%d]<->A[%d]\n", i, j); }
        else printf("    i>=j，不交换，退出\n");
        if (round > 6) { printf("  ... 太多轮，停\n"); return; }
    }
    printf("  外层循环退出: i=%d j=%d\n", i, j);
}

int main() {
    int A[4] = {2, 4, 6, 8};
    printf("输入: 2 4 6 8  (n=4)\n");
    convert_traced(A, 4);
    printf("结果: ");
    for (int k = 0; k < 4; ++k) printf("%d ", A[k]);
    printf("\n");
}
