// mystl/graph.h
// 自编图（邻接矩阵表示）。用于 exp3 的校园导航。
// 顶点编号从 0 到 n-1（内部），与文件中的“01/02/...”编号通过解析层映射。
#ifndef MYSTL_GRAPH_H
#define MYSTL_GRAPH_H

#include "vector.h"

namespace mystl {

// 邻接矩阵图，边带整数权值（距离）。inf 表示无边。
class Graph {
public:
    using size_type = std::size_t;

    static const int INF = 2147483647; // 用大数表示不可达，注意避免加法溢出

    Graph() : n_(0) {}

    // n：顶点数；初始化 n×n 邻接矩阵，对角线 0，其余 INF
    void init(size_type n) {
        n_ = n;
        adj_.resize(n);
        for (size_type i = 0; i < n; ++i) {
            adj_[i].resize(n);
            for (size_type j = 0; j < n; ++j)
                adj_[i][j] = (i == j) ? 0 : INF;
        }
    }

    size_type size() const { return n_; }

    // 设置无向边（双向）
    void add_edge(size_type u, size_type v, int w) {
        adj_[u][v] = w;
        adj_[v][u] = w;
    }

    // 关闭一条边（封路）：双向设为 INF
    void close_edge(size_type u, size_type v) {
        adj_[u][v] = INF;
        adj_[v][u] = INF;
    }

    // 恢复一条边：调用前需先关闭，恢复时需要原权值，故这里由调用方用 add_edge 恢复。
    // 提供 weight(u,v) 供查询。
    int weight(size_type u, size_type v) const { return adj_[u][v]; }

    bool has_edge(size_type u, size_type v) const {
        return adj_[u][v] != INF;
    }

private:
    size_type n_;
    Vector< Vector<int> > adj_;
};

} // namespace mystl

#endif // MYSTL_GRAPH_H
