#include <iostream>

int* bad() {
    int arr[5] = {1, 2, 3, 4, 5};
    return arr;    
}
int* good() {
    int* arr=new int[5]; 
    for (int i = 0; i < 5; i++) arr[i] = i + 1;
    return arr;    
}         
int main(){
    int* a=bad();
    for (int i = 0; i < 5; i++) std::cout << a[i] << " ";
    std::cout << "\n";
    int* b=good();
    for (int i = 0; i < 5; i++) std::cout << b[i] << " ";
    std::cout << "\n";
    delete[] b;
    return 0;
}