#include<iostream>
template<typename T>
class Array{
public:
    T *data;
    size_t  size;      
    size_t  capacity;
    void growth()
    {
        capacity = (capacity == 0) ? 1 : capacity * 2;           
        T* temp=data;
        data=new T[capacity];
        for(size_t i=0;i<size;i++){
            data[i]=temp[i];
        }
        delete [] temp;
        start=data;
        end=data+size;
    }
public:
    T* start=nullptr;
    T* end=nullptr;
    Array()
        :data(new T[0]()),size(0),capacity(0),start(data),end(data){}
    explicit Array(int a)
        :data(new T[a]()),size(a),capacity(a),start(data),end(data+a){}
    Array(const Array& other)
        :data(new T[other.capacity]),size(other.size),capacity(other.capacity),start(data),end(data+other.size){
            for(size_t i=0;i<other.size;i++){
                this->data[i]=other.data[i];
            }
        }
    ~Array(){
        delete [] data;
        start=nullptr;
        end=nullptr;
    }
    Array &operator =(const Array& other){

        if (this == &other) return *this;        
        T* newdata = new T[other.capacity];        
        for (size_t i = 0; i < other.size; i++) newdata[i] = other.data[i];
        delete[] data;                             
        data = newdata;
        start = data;  end = data + other.size;
        size = other.size;  capacity = other.capacity;
        return *this;                              

                    
}
    void insert(const T& a){
        if(size==capacity){growth();}
        size++;
        data[size-1]=a;
        end=data+size;
    }
    void pop()
    {
        if (size == 0) return;
        --size;
        data[size] = T{};
        end = data + size;
    }
};