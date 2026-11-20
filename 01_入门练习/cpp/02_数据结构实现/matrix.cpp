#include <iostream>
#include <algorithm> 
#include <cstddef>
template <typename T>
class matrix{
    private:
        std::size_t rows_=0;
        std::size_t cols_=0;
        T* data_;
    public:
        matrix(std::size_t r,std::size_t c,const T& a)
       :rows_(r), cols_(c), data_ (new T [r*c]()){
        std::fill_n(data_, r * c, a);
        std::cout<<"created"<<'\n';
       }

       ~matrix()
       {
        std::cout<<"deleting"<<'\n';
        delete[] data_;
        std::cout<<"deleted"<<'\n';
       }
       void print()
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
       T &at(std::size_t i,std::size_t j){
            return data_[i*cols_+j];
       }
        matrix(const matrix& o)
        : rows_(o.rows_), cols_(o.cols_), data_(new T[o.rows_ * o.cols_]) {
        std::copy(o.data_, o.data_ + rows_ * cols_, data_);
       }
       matrix& operator=(const matrix& o) {
           if (this == &o) return *this;               // 自赋值保护

            T* new_data = new T[o.rows_ * o.cols_];     // 先分配成功
            std::copy(o.data_, o.data_ + o.rows_ * o.cols_, new_data);

            delete[] data_;                             // 再释放旧的
            data_   = new_data;
            rows_   = o.rows_;
            cols_   = o.cols_;
            return *this;

       }  
};

int main(){
     matrix<int> test_(5,6,6);
        for (std::size_t i = 0; i < 5; ++i){
            for (std::size_t j = 0; j < 6; ++j){
            test_.at(i, j) = static_cast<int>(i * 10 + j);
        }
    }
    test_.print();
    matrix<int> b(2,34,4);
    b=test_;
    b.print();
   
}