// mystl_test.cpp —— mystl 自编库验证入口
// 对 mystl/ 中实现的各数据结构做基本功能测试（插入/删除/查找/遍历/排序等）。
// 覆盖：向量、列表、栈、队列、位图、二叉树、BST、AVL、散列表、
//       完全二叉堆优先级队列、左式堆、图（邻接矩阵）。
//
// 编译（在 DS2026 根目录）：
//   g++ -std=c++11 -O2 mystl_test.cpp -I mystl -o mystl_test.exe
// 运行：./mystl_test.exe

#include <cstdio>
#include <string>
#include "mystl/vector.h"
#include "mystl/list.h"
#include "mystl/stack.h"
#include "mystl/queue.h"
#include "mystl/bitmap.h"
#include "mystl/binary_tree.h"
#include "mystl/bst.h"
#include "mystl/avl.h"
#include "mystl/hash_table.h"
#include "mystl/priority_queue.h"
#include "mystl/leftist_heap.h"
#include "mystl/graph.h"

using namespace mystl;

static int g_fail = 0;

#define CHECK(cond, name) do { \
    if (!(cond)) { ++g_fail; printf("  [FAIL] %s\n", name); } \
} while (0)

int main() {
    printf("mystl 自编库验证\n");

    // --- 向量 ---
    {
        Vector<int> v;
        for (int i = 0; i < 10; ++i) v.push_back(i * i);
        CHECK(v.size() == 10 && v[3] == 9 && v.back() == 81, "Vector");
    }

    // --- 列表 ---
    {
        List<int> L;
        L.push_back(1); L.push_back(2); L.push_front(0);
        CHECK(L.size() == 3 && L.front() == 0 && L.back() == 2, "List");
        L.pop_front(); L.pop_back();
        CHECK(L.size() == 1 && L.front() == 1, "List pop");
    }

    // --- 栈 ---
    {
        Stack<int> s;
        s.push(1); s.push(2); s.push(3);
        CHECK(s.top() == 3, "Stack");
        s.pop();
        CHECK(s.top() == 2 && s.size() == 2, "Stack pop");
    }

    // --- 队列 ---
    {
        Queue<int> q;
        q.push(1); q.push(2); q.push(3);
        CHECK(q.front() == 1, "Queue");
        q.pop();
        CHECK(q.front() == 2 && q.size() == 2, "Queue pop");
    }

    // --- 位图 ---
    {
        Bitmap bm;
        bm.push_code("101");
        bm.push_code("01");
        CHECK(bm.length() == 5, "Bitmap length");
        CHECK(bm.bit(0) == 1 && bm.bit(1) == 0 && bm.bit(2) == 1 &&
              bm.bit(3) == 0 && bm.bit(4) == 1, "Bitmap bits");
    }

    // --- 二叉树 ---
    {
        BinTreeNode<int>* root = new BinTreeNode<int>();
        root->val_ = 1;
        root->left_ = new BinTreeNode<int>(); root->left_->val_ = 2;
        root->right_ = new BinTreeNode<int>(); root->right_->val_ = 3;
        CHECK(root->left_->val_ == 2 && root->right_->val_ == 3, "BinaryTree");
        delete root->left_; delete root->right_; delete root;
    }

    // --- BST ---
    {
        BST<int> bst;
        int a[] = {5, 3, 7, 2, 4, 6, 8};
        for (int i = 0; i < 7; ++i) bst.insert(a[i]);
        CHECK(bst.size() == 7 && bst.find(7) && !bst.find(99), "BST");
        bst.remove(5);
        CHECK(bst.size() == 6 && !bst.find(5), "BST remove");
        CHECK(bst.min() && *bst.min() == 2 && *bst.max() == 8, "BST min/max");
    }

    // --- AVL ---
    {
        AVL<int> avl;
        for (int i = 1; i <= 100; ++i) avl.insert(i); // 顺序插入仍保持平衡
        CHECK(avl.height() <= 8, "AVL balance");
        CHECK(avl.find(50) && !avl.find(0), "AVL find");
        for (int i = 1; i <= 50; ++i) avl.remove(i);
        CHECK(avl.size() == 50 && !avl.find(1) && avl.find(51), "AVL remove");
    }

    // --- 散列表 ---
    {
        HashTable ht;
        ht.insert("apple", 3);
        ht.insert("banana", 2);
        ht.insert("cherry", 1);
        int v = 0;
        CHECK(ht.find("banana", v) && v == 2, "HashTable find");
        CHECK(!ht.find("durian", v), "HashTable miss");
        ht.insert("banana", 99);
        CHECK(ht.find("banana", v) && v == 99, "HashTable update");
        ht.erase("apple");
        CHECK(ht.size() == 2 && !ht.find("apple", v), "HashTable erase");
    }

    // --- 完全二叉堆优先队列 ---
    {
        PriorityQueue<int> pq;
        int a[] = {9, 3, 7, 1, 5};
        for (int i = 0; i < 5; ++i) pq.push(a[i]);
        int expect[] = {1, 3, 5, 7, 9};
        int idx = 0; bool ok = true;
        while (!pq.empty()) {
            if (pq.top() != expect[idx]) ok = false;
            pq.pop(); ++idx;
        }
        CHECK(ok && idx == 5, "PriorityQueue (complete heap)");
    }

    // --- 左式堆 ---
    {
        LeftistHeap<int> h1, h2;
        h1.push(10); h1.push(20);
        h2.push(5); h2.push(15);
        h1.merge_with(h2);
        CHECK(h1.top() == 5 && h1.size() == 4, "LeftistHeap merge");
        h1.pop();
        CHECK(h1.top() == 10, "LeftistHeap pop");
    }

    // --- 图（邻接矩阵） ---
    {
        Graph g;
        g.init(4);
        g.add_edge(0, 1, 10);
        g.add_edge(0, 2, 20);
        g.add_edge(1, 3, 30);
        CHECK(g.size() == 4 && g.has_edge(0, 1) && g.has_edge(1, 0), "Graph edge");
        CHECK(g.weight(0, 2) == 20 && g.weight(1, 3) == 30, "Graph weight");
        CHECK(!g.has_edge(2, 3), "Graph no-edge");
    }

    if (g_fail == 0) {
        printf("全部结构验证通过\n");
        return 0;
    } else {
        printf("%d 项失败\n", g_fail);
        return 1;
    }
}
