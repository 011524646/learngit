#include "matrix.h"
#include <algorithm>
template <typename T>
       Matrix<T>::Matrix(std::size_t r,std::size_t c,const T& a)
       :rows_(r), cols_(c), data_ (new T [r*c]()){
        std::fill_n(data_, r * c, a);
        std::cout<<"created"<<'\n';
       }
template <typename T>
       Matrix<T>::~Matrix()
       {
        std::cout<<"deleting"<<'\n';
        delete[] data_;
        std::cout<<"deleted"<<'\n';
       }
template <typename T>       
       void Matrix<T>::print()
       {
        for(std::size_t i=0;i<this->rows_;i++)
        {
            for(std::size_t j=0;j<this->cols_;j++)
            {
                std::cout<<data_[i*cols_+j]<<' ';
            }
            std::cout<<'\n';
        }
       }
template <typename T>       
       T & Matrix<T>:: at(std::size_t i,std::size_t j){
            return data_[i*cols_+j];
       }
template <typename T>       
        Matrix<T>::Matrix (const Matrix& o)
        : rows_(o.rows_), cols_(o.cols_), data_(new T[o.rows_ * o.cols_]) {
        std::copy(o.data_, o.data_ + rows_ * cols_, data_);
       }
template <typename T>       
        Matrix<T>& Matrix<T>::operator=(const Matrix& o) {
           if (this == &o) return *this;               // 自赋值保护

            T* new_data = new T[o.rows_ * o.cols_];     // 先分配成功
            std::copy(o.data_, o.data_ + o.rows_ * o.cols_, new_data);

            delete[] data_;                             // 再释放旧的
            data_   = new_data;
            rows_   = o.rows_;
            cols_   = o.cols_;
            return *this;

       }  

template class Matrix<int>;
template class Matrix<double>;