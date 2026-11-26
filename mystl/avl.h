// mystl/avl.h
// 自编 AVL 树（平衡二叉搜索树）。支持插入、删除、查找，通过旋转维持高度平衡。
// 覆盖任务书"搜索树（AVL）"结构。
#ifndef MYSTL_AVL_H
#define MYSTL_AVL_H

#include <cstddef>
#include <algorithm>

namespace mystl {

template <typename T>
class AVL {
public:
    using size_type = std::size_t;

    struct Node {
        T val;
        Node* left;
        Node* right;
        int height;
        Node(const T& v) : val(v), left(nullptr), right(nullptr), height(1) {}
    };

    AVL() : root_(nullptr), size_(0) {}
    ~AVL() { clear(); }

    size_type size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void insert(const T& v) { root_ = insert_impl(root_, v); }
    void remove(const T& v) { root_ = remove_impl(root_, v); }

    bool find(const T& v) const {
        Node* p = root_;
        while (p) {
            if (v < p->val) p = p->left;
            else if (p->val < v) p = p->right;
            else return true;
        }
        return false;
    }

    int height() const { return root_ ? root_->height : 0; }

    void clear() { clear_impl(root_); root_ = nullptr; size_ = 0; }

    Node* root() { return root_; }
    const Node* root() const { return root_; }

private:
    static int h(Node* p) { return p ? p->height : 0; }
    static int bf(Node* p) { return h(p->left) - h(p->right); }
    static void update(Node* p) {
        p->height = std::max(h(p->left), h(p->right)) + 1;
    }

    static Node* rot_right(Node* y) {
        Node* x = y->left;
        Node* t = x->right;
        x->right = y;
        y->left = t;
        update(y);
        update(x);
        return x;
    }

    static Node* rot_left(Node* x) {
        Node* y = x->right;
        Node* t = y->left;
        y->left = x;
        x->right = t;
        update(x);
        update(y);
        return y;
    }

    static Node* balance(Node* p) {
        update(p);
        int b = bf(p);
        if (b > 1) {               // 左高
            if (bf(p->left) < 0) p->left = rot_left(p->left); // LR
            return rot_right(p);
        }
        if (b < -1) {              // 右高
            if (bf(p->right) > 0) p->right = rot_right(p->right); // RL
            return rot_left(p);
        }
        return p;
    }

    Node* insert_impl(Node* p, const T& v) {
        if (!p) { ++size_; return new Node(v); }
        if (v < p->val) p->left = insert_impl(p->left, v);
        else if (p->val < v) p->right = insert_impl(p->right, v);
        else return p;             // 相等不重复插入
        return balance(p);
    }

    Node* remove_impl(Node* p, const T& v) {
        if (!p) return nullptr;
        if (v < p->val) {
            p->left = remove_impl(p->left, v);
        } else if (p->val < v) {
            p->right = remove_impl(p->right, v);
        } else {
            if (!p->left || !p->right) {
                Node* c = p->left ? p->left : p->right;
                delete p;
                --size_;
                return c;
            }
            Node* m = p->right;
            while (m->left) m = m->left;
            p->val = m->val;
            p->right = remove_impl(p->right, m->val);
        }
        return balance(p);
    }

    void clear_impl(Node* p) {
        if (!p) return;
        clear_impl(p->left);
        clear_impl(p->right);
        delete p;
    }

    Node* root_;
    size_type size_;
};

} // namespace mystl

#endif // MYSTL_AVL_H
