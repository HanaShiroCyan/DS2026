// mystl/list.h
// 自编双向链表（带头结点）。覆盖任务书"列表"结构。
// 支持 push_back / push_front / pop_back / pop_front、迭代遍历、按值查找。
#ifndef MYSTL_LIST_H
#define MYSTL_LIST_H

#include <cstddef>

namespace mystl {

template <typename T>
class List {
public:
    using size_type = std::size_t;

    struct Node {
        T val;
        Node* prev;
        Node* next;
        Node(const T& v = T(), Node* p = nullptr, Node* n = nullptr)
            : val(v), prev(p), next(n) {}
    };

    List() {
        head_ = new Node();
        head_->prev = head_;
        head_->next = head_;
        size_ = 0;
    }

    ~List() { clear(); delete head_; }

    List(const List& other) : List() {
        for (const Node* p = other.head_->next; p != other.head_; p = p->next)
            push_back(p->val);
    }

    List& operator=(const List& other) {
        if (this != &other) {
            List tmp(other);
            swap(tmp);
        }
        return *this;
    }

    size_type size() const { return size_; }
    bool empty() const { return size_ == 0; }

    T& front() { return head_->next->val; }
    const T& front() const { return head_->next->val; }
    T& back() { return head_->prev->val; }
    const T& back() const { return head_->prev->val; }

    void push_back(const T& v) { insert_before(head_, v); }
    void push_front(const T& v) { insert_before(head_->next, v); }

    void pop_back() {
        if (empty()) return;
        erase(head_->prev);
    }
    void pop_front() {
        if (empty()) return;
        erase(head_->next);
    }

    void clear() {
        Node* p = head_->next;
        while (p != head_) {
            Node* q = p->next;
            delete p;
            p = q;
        }
        head_->prev = head_;
        head_->next = head_;
        size_ = 0;
    }

    // 在 pos 之前插入
    void insert(Node* pos, const T& v) { insert_before(pos, v); }

    // 删除 pos 指向的结点，返回其后继
    Node* erase(Node* pos) {
        Node* ret = pos->next;
        pos->prev->next = pos->next;
        pos->next->prev = pos->prev;
        delete pos;
        --size_;
        return ret;
    }

    // 查找第一个值等于 v 的结点，找不到返回 end()
    Node* find(const T& v) {
        for (Node* p = head_->next; p != head_; p = p->next)
            if (p->val == v) return p;
        return head_;
    }

    // 迭代器（简化：直接用 Node*）
    Node* begin() { return head_->next; }
    Node* end() { return head_; }
    const Node* begin() const { return head_->next; }
    const Node* end() const { return head_; }

    void swap(List& other) {
        Node* th = head_; head_ = other.head_; other.head_ = th;
        size_type ts = size_; size_ = other.size_; other.size_ = ts;
    }

private:
    void insert_before(Node* pos, const T& v) {
        Node* nd = new Node(v, pos->prev, pos);
        pos->prev->next = nd;
        pos->prev = nd;
        ++size_;
    }

    Node* head_;      // 哨兵头结点
    size_type size_;
};

} // namespace mystl

#endif // MYSTL_LIST_H
