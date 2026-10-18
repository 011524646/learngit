#include <iostream>
#include<vector>
#include<algorithm>
template<typename T>
void insertion_sort(T* begin,T* end){
    T* key=begin+1;
    while(key<end){
        T* cur=key;
        T temp=*key;
        while(cur>begin&&temp<*(cur-1)){
            *cur=*(cur-1);
            cur--;
        }
        *cur=temp;
        key++;
    }
}
template<typename T>
T* partition(T*begin, T*end){
    if (begin == end) return begin;
    T pivot=*begin;
    T*left=begin;
    T*right=end-1;
    while (left < right) {
        while( left < right&& *right > pivot) right--;
        if(left < right){*left=*right;++left;}
        while( left < right&&*left<=pivot) left++;
        if(left < right){*right=*left;--right;}        
    }
    *left = pivot;
    return left;
}
template<typename T>
void quick_sort(T* begin,T* end){
    if (begin >= end) return;
    T* p = partition(begin, end);
    quick_sort(begin,p);
    quick_sort(p+1,end);
}
template<typename T>
void sift_down(T *a,int n,int i){
    while(1){
        int largest=i;
        int l = 2*i + 1, r = 2*i + 2;
        if(l<n&&a[l]>a[largest])largest=l;
        if(r<n&&a[r]>a[largest])largest=r;
        if(i==largest)break;
        std::swap(a[largest],a[i]);
        i=largest;
    }
}
template<typename T>
void heap_sort(T*begin,T*end){
    int n = end-begin;
        for(int i=(n-1)/2;i>=0;i--){
            sift_down(begin,n,i);
        }
        for(int i=(n-1);i>0;i--){
            std::swap(*begin,*(begin+n-1));
            n--;
            sift_down(begin,n,0);
        }
}
int main(){
    std::vector<int> v={3,1,3,54,1,5,1,3,5,1,2,5,9,1,21};
    int n=v.size();
    heap_sort(v.data(), v.data()+v.size());
    for(int i=0;i<n;i++){
        std::cout<<v[i]<<' ';
    }
}