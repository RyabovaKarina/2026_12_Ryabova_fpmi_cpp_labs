#pragma once

#include <cstddef>
#include <initializer_list>
#include <ostream>

class Vector {
public:
    Vector();
    Vector(std::size_t size);
    Vector(std::initializer_list<int> init);
    Vector(const Vector& other);
    ~Vector(); 

    void Swap(Vector& other);
    Vector& operator=(const Vector& other);

    int& operator[](std::size_t index);
    const int& operator[](std::size_t index) const;

    int& At(std::size_t index);
    const int& At(std::size_t index) const;

    std::size_t Size() const;
    std::size_t Capacity() const;
  
    void PopBack();
    void Clear();
    void Reserve(std::size_t new_capacity);
    void PushBack(int value);
    
private:
    int* data_;
    std::size_t size_;
    std::size_t capacity_;
};

std::ostream& operator<<(std::ostream& os, const Vector& v);