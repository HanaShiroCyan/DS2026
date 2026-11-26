// mystl/leftist_heap.h
// 自编左式堆（Leftist Heap，可合并的最小优先级队列）。
// 覆盖任务书"优先级队列（左式堆）"结构。
// 关键不变量：任一结点左孩子的 NPL >= 右孩子的 NPL，合并 O(log n)。
#ifndef MYSTL_LEFTIST_HEAP_H
#define MYSTL_LEFTIST_HEAP_H

#include <cstddef>
#include <functional>

namespace mystl {

template <typename T, typename Cmp = std::less<T> >
class LeftistHeap {
public:
    using size_type = std::size_t;

    struct Node {
        T val;
        Node* left;
        Node* right;
        int npl;   // null path length
        Node(const T& v) : val(v), left(nullptr), right(nullptr), npl(0) {}
    };

    LeftistHeap() : root_(nullptr), size_(0) {}
    ~LeftistHeap() { clear(); }

    size_type size() const { return size_; }
    bool empty() const { return size_ == 0; }
    const T& top() const { return root_->val; }

    void push(const T& v) {
        Node* nd = new Node(v);
        root_ = merge(root_, nd);
        ++size_;
    }

    void pop() {
        if (!root_) return;
        Node* old = root_;
        root_ = merge(old->left, old->right);
        delete old;
        --size_;
    }

    // 与另一个堆合并（合并后 other 为空）
    void merge_with(LeftistHeap& other) {
        root_ = merge(root_, other.root_);
        size_ += other.size_;
        other.root_ = nullptr;
        other.size_ = 0;
    }

    void clear() { clear_impl(root_); root_ = nullptr; size_ = 0; }

private:
    // 核心合并：返回以两个根为根的合并堆
    Node* merge(Node* a, Node* b) {
        if (!a) return b;
        if (!b) return a;
        // 保证 a 是"更小"的根（按 Cmp）
        if (cmp_(b->val, a->val)) { Node* t = a; a = b; b = t; }
        a->right = merge(a->right, b);
        // 维持左式性质：左孩子 NPL >= 右孩子 NPL
        if (!a->left || a->left->npl < a->right->npl) {
            Node* t = a->left; a->left = a->right; a->right = t;
        }
        a->npl = a->right ? a->right->npl + 1 : 0;
        return a;
    }

    void clear_impl(Node* p) {
        if (!p) return;
        clear_impl(p->left);
        clear_impl(p->right);
        delete p;
    }

    Node* root_;
    size_type size_;
    Cmp cmp_;
};

} // namespace mystl

#endif // MYSTL_LEFTIST_HEAP_H
