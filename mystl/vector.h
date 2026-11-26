// mystl/vector.h
// 自编动态数组（向量），供 exp4 排序及各实验使用。
// 兼容 C++11/14（也兼容 C++17），不依赖任何 C++17 独有特性。
#ifndef MYSTL_VECTOR_H
#define MYSTL_VECTOR_H

#include <cstddef>   // size_t
#include <algorithm> // std::swap, std::copy, std::move
#include <utility>   // std::move
#include <stdexcept> // std::out_of_range

namespace mystl {

template <typename T>
class Vector {
public:
    using size_type = std::size_t;

    Vector() : data_(nullptr), size_(0), cap_(0) {}

    explicit Vector(size_type n) : data_(nullptr), size_(n), cap_(n) {
        if (n > 0) data_ = new T[n]();
    }

    Vector(size_type n, const T& val) : data_(nullptr), size_(n), cap_(n) {
        if (n > 0) {
            data_ = new T[n];
            for (size_type i = 0; i < n; ++i) data_[i] = val;
        }
    }

    Vector(const Vector& other) : data_(nullptr), size_(0), cap_(0) {
        reserve(other.size_);
        for (size_type i = 0; i < other.size_; ++i)
            data_[i] = other.data_[i];
        size_ = other.size_;
    }

    Vector& operator=(const Vector& other) {
        if (this != &other) {
            Vector tmp(other);
            swap(tmp);
        }
        return *this;
    }

    ~Vector() { delete[] data_; }

    // 容量与大小
    size_type size() const { return size_; }
    size_type capacity() const { return cap_; }
    bool empty() const { return size_ == 0; }

    void reserve(size_type n) {
        if (n <= cap_) return;
        T* nd = new T[n];
        for (size_type i = 0; i < size_; ++i)
            nd[i] = data_[i];
        delete[] data_;
        data_ = nd;
        cap_ = n;
    }

    void resize(size_type n) {
        if (n <= size_) { size_ = n; return; }
        reserve(n);
        for (size_type i = size_; i < n; ++i) data_[i] = T();
        size_ = n;
    }

    void clear() { size_ = 0; }

    // 访问
    T& operator[](size_type i) { return data_[i]; }
    const T& operator[](size_type i) const { return data_[i]; }

    T& at(size_type i) {
        if (i >= size_) throw std::out_of_range("Vector::at");
        return data_[i];
    }
    const T& at(size_type i) const {
        if (i >= size_) throw std::out_of_range("Vector::at");
        return data_[i];
    }

    T& front() { return data_[0]; }
    const T& front() const { return data_[0]; }
    T& back() { return data_[size_ - 1]; }
    const T& back() const { return data_[size_ - 1]; }

    T* begin() { return data_; }
    const T* begin() const { return data_; }
    T* end() { return data_ + size_; }
    const T* end() const { return data_ + size_; }

    T* data() { return data_; }
    const T* data() const { return data_; }

    // 修改
    void push_back(const T& v) {
        if (size_ == cap_) reserve(cap_ == 0 ? 1 : cap_ * 2);
        data_[size_++] = v;
    }
    void pop_back() { if (size_ > 0) --size_; }

    void swap(Vector& other) {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(cap_, other.cap_);
    }

private:
    T* data_;
    size_type size_;
    size_type cap_;
};

} // namespace mystl

#endif // MYSTL_VECTOR_H
