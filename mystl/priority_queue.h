// mystl/priority_queue.h
// 自编完全二叉堆优先级队列（最小堆）。
// 用于 exp2 的 Huffman 建树。模板参数 Cmp 提供比较规则。
#ifndef MYSTL_PRIORITY_QUEUE_H
#define MYSTL_PRIORITY_QUEUE_H

#include "vector.h"
#include <functional>

namespace mystl {

template <typename T, typename Cmp = std::less<T> >
class PriorityQueue {
public:
    using size_type = std::size_t;

    PriorityQueue() {}

    bool empty() const { return heap_.empty(); }
    size_type size() const { return heap_.size(); }

    const T& top() const { return heap_[0]; }

    void push(const T& val) {
        heap_.push_back(val);
        sift_up(heap_.size() - 1);
    }

    void pop() {
        if (heap_.empty()) return;
        heap_[0] = heap_.back();
        heap_.pop_back();
        if (!heap_.empty()) sift_down(0);
    }

private:
    void sift_up(size_type i) {
        while (i > 0) {
            size_type p = (i - 1) / 2;
            if (cmp_(heap_[i], heap_[p])) {
                T tmp = heap_[i]; heap_[i] = heap_[p]; heap_[p] = tmp;
                i = p;
            } else break;
        }
    }

    void sift_down(size_type i) {
        size_type n = heap_.size();
        for (;;) {
            size_type l = 2 * i + 1, r = 2 * i + 2, m = i;
            if (l < n && cmp_(heap_[l], heap_[m])) m = l;
            if (r < n && cmp_(heap_[r], heap_[m])) m = r;
            if (m == i) break;
            T tmp = heap_[i]; heap_[i] = heap_[m]; heap_[m] = tmp;
            i = m;
        }
    }

    Vector<T> heap_;
    Cmp cmp_;
};

} // namespace mystl

#endif // MYSTL_PRIORITY_QUEUE_H
