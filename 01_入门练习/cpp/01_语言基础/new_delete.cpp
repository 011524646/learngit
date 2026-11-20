#include <iostream>
int main(){
    int *p =new int(42);
    std::cout<<*p<<'\n';
    int *arr=new int[4];
    for (int i = 0; i < 4; i++) arr[i] = i * i;
    for (int i = 0; i < 4; i++) std::cout << arr[i] << " ";
    delete p;
    delete[] arr;
}