// mystl/bst.h
// 自编二叉搜索树（BST）。支持插入、删除、查找、中序有序遍历。
// 覆盖任务书"搜索树（BST）"结构。
#ifndef MYSTL_BST_H
#define MYSTL_BST_H

#include <cstddef>

namespace mystl {

template <typename T>
class BST {
public:
    using size_type = std::size_t;

    struct Node {
        T val;
        Node* left;
        Node* right;
        Node(const T& v, Node* l = nullptr, Node* r = nullptr)
            : val(v), left(l), right(r) {}
    };

    BST() : root_(nullptr), size_(0) {}
    ~BST() { clear(); }

    size_type size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void insert(const T& v) { root_ = insert_impl(root_, v); }

    bool find(const T& v) const {
        Node* p = root_;
        while (p) {
            if (v < p->val) p = p->left;
            else if (p->val < v) p = p->right;
            else return true;
        }
        return false;
    }

    // 删除值为 v 的结点（若存在）
    void remove(const T& v) { root_ = remove_impl(root_, v); }

    // 最小值 / 最大值
    const T* min() const {
        if (!root_) return nullptr;
        Node* p = root_;
        while (p->left) p = p->left;
        return &p->val;
    }
    const T* max() const {
        if (!root_) return nullptr;
        Node* p = root_;
        while (p->right) p = p->right;
        return &p->val;
    }

    void clear() { clear_impl(root_); root_ = nullptr; size_ = 0; }

    Node* root() { return root_; }
    const Node* root() const { return root_; }

private:
    Node* insert_impl(Node* p, const T& v) {
        if (!p) { ++size_; return new Node(v); }
        if (v < p->val) p->left = insert_impl(p->left, v);
        else if (p->val < v) p->right = insert_impl(p->right, v);
        // 相等值不重复插入
        return p;
    }

    Node* remove_impl(Node* p, const T& v) {
        if (!p) return nullptr;
        if (v < p->val) {
            p->left = remove_impl(p->left, v);
        } else if (p->val < v) {
            p->right = remove_impl(p->right, v);
        } else {
            // 命中
            if (!p->left) {
                Node* r = p->right; delete p; --size_; return r;
            }
            if (!p->right) {
                Node* l = p->left; delete p; --size_; return l;
            }
            // 双子树：用右子树最小值替换
            Node* m = p->right;
            while (m->left) m = m->left;
            p->val = m->val;
            p->right = remove_impl(p->right, m->val);
        }
        return p;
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

#endif // MYSTL_BST_H
