#include "swap.h"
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