// mystl/stack.h
// 自编栈（基于自编 Vector）。用于 exp1 的操作数栈与运算符栈。
#ifndef MYSTL_STACK_H
#define MYSTL_STACK_H

#include "vector.h"

namespace mystl {

template <typename T>
class Stack {
public:
    using size_type = std::size_t;

    Stack() {}

    bool empty() const { return v_.empty(); }
    size_type size() const { return v_.size(); }

    T& top() { return v_.back(); }
    const T& top() const { return v_.back(); }

    void push(const T& val) { v_.push_back(val); }
    void pop() { v_.pop_back(); }

    void clear() { v_.clear(); }

private:
    Vector<T> v_;
};

} // namespace mystl

#endif // MYSTL_STACK_H
