// mystl/queue.h
// 自编队列（环形数组实现）。用于 exp3 的 BFS。
#ifndef MYSTL_QUEUE_H
#define MYSTL_QUEUE_H

#include <cstddef>
#include <stdexcept>

namespace mystl {

template <typename T>
class Queue {
public:
    using size_type = std::size_t;

    Queue() : data_(nullptr), cap_(0), head_(0), tail_(0), count_(0) {}

    ~Queue() { delete[] data_; }

    bool empty() const { return count_ == 0; }
    size_type size() const { return count_; }

    void push(const T& val) {
        if (count_ == cap_) grow();
        data_[tail_] = val;
        tail_ = (tail_ + 1) % cap_;
        ++count_;
    }

    void pop() {
        if (count_ == 0) return;
        head_ = (head_ + 1) % cap_;
        --count_;
    }

    T& front() { return data_[head_]; }
    const T& front() const { return data_[head_]; }

    void clear() { head_ = tail_ = count_ = 0; }

private:
    void grow() {
        size_type ncap = (cap_ == 0) ? 8 : cap_ * 2;
        T* nd = new T[ncap];
        for (size_type i = 0; i < count_; ++i)
            nd[i] = data_[(head_ + i) % cap_];
        delete[] data_;
        data_ = nd;
        head_ = 0;
        tail_ = count_;
        cap_ = ncap;
    }

    T* data_;
    size_type cap_;
    size_type head_;
    size_type tail_;
    size_type count_;
};

} // namespace mystl

#endif // MYSTL_QUEUE_H
