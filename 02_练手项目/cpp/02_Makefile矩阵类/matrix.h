#pragma once                      // ← 头文件保护，必须有
#include <cstddef>
#include <iostream>
template <typename T>
class Matrix{
    private:
        std::size_t rows_=0;
        std::size_t cols_=0;
        T* data_;
    public:
        Matrix(std::size_t r,std::size_t c,const T& a);
       ~Matrix();
       void print();
       T &at(std::size_t i,std::size_t j);
        Matrix(const Matrix& o);
       Matrix& operator=(const Matrix& o) ;
};
