#include <iostream>
#include "swap.h"
int main() {
    int x = 1, y = 2;

    swap_ptr(&x, &y);
    std::cout << "swap_ptr : x=" << x << " y=" << y << '\n';

    x = 1; y = 2;                       // 复位
    swap_ref(x, y);
    std::cout << "swap_ref : x=" << x << " y=" << y << '\n';	
    std::cout<<"hello world"<<'\n';

    return 0;
}