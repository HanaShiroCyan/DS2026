// mystl/binary_tree.h
// 自编二叉树（带父指针）。用于 exp2 构建 Huffman 树。
// 结点可携带权重、字符等；通过左右指针合并。
#ifndef MYSTL_BINARY_TREE_H
#define MYSTL_BINARY_TREE_H

#include <cstddef>

namespace mystl {

template <typename T>
class BinTreeNode {
public:
    BinTreeNode() : val_(), left_(nullptr), right_(nullptr) {}
    explicit BinTreeNode(const T& v) : val_(v), left_(nullptr), right_(nullptr) {}

    T val_;
    BinTreeNode* left_;
    BinTreeNode* right_;
};

// 一个轻量二叉树句柄：只保存根指针，负责释放整棵子树。
template <typename T>
class BinaryTree {
public:
    BinaryTree() : root_(nullptr) {}
    explicit BinaryTree(BinTreeNode<T>* r) : root_(r) {}

    // 合并两棵树生成新根（用于 Huffman 建树）
    static BinaryTree merge(BinaryTree& a, BinaryTree& b, const T& root_val) {
        BinTreeNode<T>* nr = new BinTreeNode<T>(root_val);
        nr->left_ = a.release();
        nr->right_ = b.release();
        return BinaryTree(nr);
    }

    BinTreeNode<T>* root() { return root_; }
    const BinTreeNode<T>* root() const { return root_; }

    BinTreeNode<T>* release() {
        BinTreeNode<T>* r = root_;
        root_ = nullptr;
        return r;
    }

    ~BinaryTree() { destroy(root_); }

private:
    void destroy(BinTreeNode<T>* n) {
        if (!n) return;
        destroy(n->left_);
        destroy(n->right_);
        delete n;
    }

    BinTreeNode<T>* root_;
};

} // namespace mystl

#endif // MYSTL_BINARY_TREE_H
