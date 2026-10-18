#include<iostream>
void f(int arr[])
{
    std::cout<<sizeof(arr)<<'\n';
}
void g(int* arr)
{
    std::cout<<sizeof(arr)<<'\n';
}

int main(){
    int a[12]={0};
    std::cout<<sizeof(a)<<'\n';
    f(a);
    g(a);
}