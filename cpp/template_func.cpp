#include <iostream>
#include <string>
template<typename T>
auto maxof(const T& a,const T& b){
    return a>b?a:b;
}
int main()
{
    auto a=3.0f;
    auto b=5.5f;
    std::string s1="abc";
    std::string s2="abdd";
    std::cout<<maxof<float>(a,b)<<'\n';
    std::cout<<maxof<std::string>(s1,s2)<<'\n';
}