#include<iostream>
int main(){
    int a=1,b=2;
    int *p1=&a;
    const int*p2=&a;
    int const *p3=&a;
    const int* const p4 = &a;
    const int &r=a;
    int* const p5=&a;
    // p1=&b;
    // p2=&b;
    // p3=&b;
    // p4=&b;
    *p5=2;
    p5=&b;
    // *p1=2;
    // *p2=4;
    // *p3=4;
    // *p4=4;
    // r=10;
    std::cout<<*p1<<*p2<<*p3<<*p4<<'\n';
}