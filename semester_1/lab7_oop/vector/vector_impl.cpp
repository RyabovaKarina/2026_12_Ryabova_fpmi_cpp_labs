#include "vector_impl.h"

Vector::Vector() 
    : data_(nullptr), size_(0), capacity_(0)
{}

Vector::Vector(std::size_t size)
    : data_(new int[size]()), size_(size), capacity_(size)
{}

Vector::Vector(std::initializer_list<int> init) 
    : data_(new int[init.size()]()), size_(init.size()), capacity_(init.size()) {    
    std::size_t i = 0;
    for (int x : init) {
        data_[i] = x;
        ++i;
    }
}

Vector::Vector(const Vector& vector) 
    :  data_(new int[vector.size_]), size_(vector.size_), capacity_(vector.size_)
{
    for (std::size_t i = 0; i < vector.size_; i++) {
        data_[i] = vector.data_[i];
    }
}

Vector::~Vector() {
    delete[] data_;
}

void Vector::Swap(Vector& other) {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

Vector& Vector::operator=(const Vector& other) {
    Vector temp(other);
    Swap(temp);
    return *this;
}

int& Vector::operator[](std::size_t index) {
    return *(data_ + index);
}

const int& Vector::operator[](std::size_t index) const {
    return *(data_ + index);
}

int& Vector::At(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Index is out of range");   
    } else {
        return *(data_ + index);
    }
}

const int& Vector::At(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Index is out of range");   
    } else {
        return *(data_ + index);
    }
}

std::size_t Vector::Size() const {
    return size_;
}

std::size_t Vector::Capacity() const {
    return capacity_;
}

void Vector::PopBack() {
    if (size_ != 0) {
        size_ = size_ - 1;
    }
}

void Vector::Clear() {
    size_ = 0;
}

void Vector::Reserve(std::size_t new_capacity) {
    if (new_capacity <= capacity_) {
        return;
    }
    int* new_data = new int[new_capacity];
    for (std::size_t i = 0; i < size_; ++i) {
        new_data[i] = data_[i];
    }
    delete[] data_;
    data_ = new_data;
    capacity_ = new_capacity;
}

void Vector::PushBack(int value) {
    std::size_t new_capacity;
    if (size_ == capacity_) {
        if (size_ != 0) {
            new_capacity = 2 * capacity_;    
        } else {
            new_capacity = 1;
        }   
        int* new_data = new int[new_capacity];                
        for (size_t i = 0; i < size_; i++) {                         
            new_data[i] = data_[i];
        }
        delete[] data_;                    
        data_ = new_data;
        capacity_ = new_capacity;
    }
    data_[size_] = value;                    
    size_++;                                     
}

std::ostream& operator<<(std::ostream& os, const Vector& v) {
    os << "[";
    for (std::size_t i = 0; i < v.Size(); ++i) {
        if (i != 0) {
            os << ", ";
        }
        os << v[i];
    }
    os << "]";
    return os;
}