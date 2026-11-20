#include"matrix.h"
int main(){
     Matrix<int> test_(5,6,6);
        for (std::size_t i = 0; i < 5; ++i){
            for (std::size_t j = 0; j < 6; ++j){
            test_.at(i, j) = static_cast<int>(i * 10 + j);
        }
    }
    test_.print();
    Matrix<int> b(2,34,4);
    b=test_;
    b.print();
   
}