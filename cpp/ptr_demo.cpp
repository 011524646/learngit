#include<iostream>
int main(){
    int x = 12;
    int* p=&x;
    std::cout<<x<<'\n';
    std::cout<<&x<<'\n';
    std::cout<<*p<<'\n';
    std::cout<<&p<<'\n';
    std::cout<<p<<'\n';
// &x == p：p = &x(地址) 。
// &p 不同：p 也是变量，有自己的地址。
    std::cout<<sizeof(x)<<"  "<<sizeof(p)<<'\n';

}
