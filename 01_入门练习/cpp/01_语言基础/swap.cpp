#include <iostream>

void swap_ptr(int* a, int* b) {
     int temp=*a;
     *a=*b;
     *b=temp;
}

void swap_ref(int& a, int& b) {
    int temp=a;
    a=b;
    b=temp;
}

int main() {
    int x = 1, y = 2;

    swap_ptr(&x, &y);
    std::cout << "swap_ptr : x=" << x << " y=" << y << '\n';

    x = 1; y = 2;                       // 复位
    swap_ref(x, y);
    std::cout << "swap_ref : x=" << x << " y=" << y << '\n';

    return 0;
}