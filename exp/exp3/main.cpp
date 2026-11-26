// exp3/main.cpp —— 中国计量大学校园导航
// 邻接矩阵建图 + 自编队列 BFS（最少路段）+ 自编 Dijkstra（最短距离）。
// 支持经停点、封路/恢复、无效编号、起终点相同、终点不可达。
//
// 数据（exp/exp3/data/）：
//   campus_map.txt            主地图 32 地点 56 道路
//   campus_map_unreachable.txt 测试地图（用于验收 01→15 不可达）
//
// 查询命令（交互式，每行一条）：
//   bfs <起> <终>                  最少路段查询
//   distance <起> <终> [经停点]    最短距离查询，可带经停点
//   close <u> <v>                  封闭一条双向道路
//   open  <u> <v>                  恢复一条双向道路
//   quit                           退出
// 编号用两位数字（01..32），带前导零。
//
// 编译：g++ -std=c++11 -O2 main.cpp -I ../../mystl -o exp3.exe

#include <cstdio>
#include <cstring>
#include <string>
#include <cstdlib>
#include "../../mystl/vector.h"
#include "../../mystl/queue.h"
#include "../../mystl/graph.h"

using mystl::Vector;
using mystl::Queue;
using mystl::Graph;

// ---------- 地点信息 ----------
struct Place {
    std::string name;
};

class CampusMap {
public:
    Graph g;
    Vector<Place> places;
    Vector<int> edge_from;   // 记录每条边的两端（用于 open 恢复权值）
    Vector<int> edge_to;
    Vector<int> edge_w;

    bool load(const char* path) {
        FILE* f = fopen(path, "r");
        if (!f) return false;
        int n, m;
        if (fscanf(f, "%d %d", &n, &m) != 2) { fclose(f); return false; }

        g.init(n);
        places.resize(n);

        char id[8];
        char name[64];
        for (int i = 0; i < n; ++i) {
            if (fscanf(f, "%s %s", id, name) != 2) { fclose(f); return false; }
            places[i].name = name;
        }

        edge_from.clear();
        edge_to.clear();
        edge_w.clear();
        for (int i = 0; i < m; ++i) {
            int u, v, w;
            if (fscanf(f, "%d %d %d", &u, &v, &w) != 3) { fclose(f); return false; }
            // 文件编号为 1..n，内部转 0..n-1
            --u; --v;
            g.add_edge(u, v, w);
            edge_from.push_back(u);
            edge_to.push_back(v);
            edge_w.push_back(w);
        }
        fclose(f);
        return true;
    }

    // 找一条边（双向），返回边索引，找不到返回 -1
    int find_edge(int u, int v) const {
        for (size_t i = 0; i < edge_from.size(); ++i)
            if ((edge_from[i] == u && edge_to[i] == v) ||
                (edge_from[i] == v && edge_to[i] == u))
                return (int)i;
        return -1;
    }
};

// ---------- BFS：最少路段 ----------
// 返回是否可达；path 存路径（内部编号），dist_edges 为路段数，dist_m 为总距离。
static bool bfs_shortest(CampusMap& cm, int s, int t,
                         Vector<int>& path, int& dist_edges, int& dist_m) {
    int n = (int)cm.g.size();
    Vector<int> dist(n, 0);
    Vector<int> prev(n, 0);
    Vector<bool> visited(n, false);

    for (int i = 0; i < n; ++i) { dist[i] = -1; prev[i] = -1; visited[i] = false; }

    Queue<int> q;
    q.push(s);
    visited[s] = true;
    dist[s] = 0;

    while (!q.empty()) {
        int u = q.front(); q.pop();
        if (u == t) break;
        for (int v = 0; v < n; ++v) {
            if (!visited[v] && cm.g.has_edge(u, v)) {
                visited[v] = true;
                dist[v] = dist[u] + 1;
                prev[v] = u;
                q.push(v);
            }
        }
    }

    if (!visited[t]) return false;

    // 还原路径
    path.clear();
    int cur = t;
    while (cur != -1) { path.push_back(cur); cur = prev[cur]; }
    // 逆序
    for (int i = 0, j = (int)path.size() - 1; i < j; ++i, --j) {
        int tmp = path[i]; path[i] = path[j]; path[j] = tmp;
    }

    dist_edges = dist[t];
    dist_m = 0;
    for (size_t i = 0; i + 1 < path.size(); ++i)
        dist_m += cm.g.weight(path[i], path[i + 1]);
    return true;
}

// ---------- Dijkstra：最短距离 ----------
static bool dijkstra_shortest(CampusMap& cm, int s, int t,
                              Vector<int>& path, int& dist_edges, int& dist_m) {
    int n = (int)cm.g.size();
    Vector<long long> dist(n, 0);
    Vector<int> prev(n, 0);
    Vector<bool> done(n, false);

    for (int i = 0; i < n; ++i) { dist[i] = 1LL << 60; prev[i] = -1; done[i] = false; }
    dist[s] = 0;

    for (int iter = 0; iter < n; ++iter) {
        // 选未确定且 dist 最小的顶点
        int u = -1;
        long long best = 1LL << 62;
        for (int i = 0; i < n; ++i) {
            if (!done[i] && dist[i] < best) { best = dist[i]; u = i; }
        }
        if (u == -1 || best >= (1LL << 60)) break; // 剩余均不可达
        done[u] = true;
        if (u == t) break;

        for (int v = 0; v < n; ++v) {
            if (!done[v] && cm.g.has_edge(u, v)) {
                long long nd = dist[u] + cm.g.weight(u, v);
                if (nd < dist[v]) { dist[v] = nd; prev[v] = u; }
            }
        }
    }

    if (dist[t] >= (1LL << 60)) return false;

    path.clear();
    int cur = t;
    while (cur != -1) { path.push_back(cur); cur = prev[cur]; }
    for (int i = 0, j = (int)path.size() - 1; i < j; ++i, --j) {
        int tmp = path[i]; path[i] = path[j]; path[j] = tmp;
    }
    dist_edges = (int)path.size() - 1;
    dist_m = (int)dist[t];
    return true;
}

// 输出路径
static void print_path(CampusMap& cm, const Vector<int>& path, int edges, int meters) {
    for (size_t i = 0; i < path.size(); ++i) {
        if (i) printf(" → ");
        printf("%02d %s", path[i] + 1, cm.places[path[i]].name.c_str());
    }
    printf("，%d 段、%d 米。\n", edges, meters);
}

int main(int argc, char** argv) {
    CampusMap cm;
    // 默认主地图；可用命令行参数指定其它地图（如不可达测试地图）。
    const char* map_path = (argc >= 2) ? argv[1] : "exp/exp3/data/campus_map.txt";
    if (!cm.load(map_path)) {
        printf("错误：找不到 %s\n", map_path);
        return 1;
    }

    char cmd[64];
    while (scanf("%s", cmd) == 1) {
        if (strcmp(cmd, "quit") == 0) break;

        if (strcmp(cmd, "bfs") == 0) {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2) { printf("用法: bfs <起> <终>\n"); continue; }
            --a; --b;
            if (a < 0 || a >= (int)cm.g.size() || b < 0 || b >= (int)cm.g.size()) {
                printf("无效地点编号\n"); continue;
            }
            Vector<int> path; int e, m;
            if (bfs_shortest(cm, a, b, path, e, m)) print_path(cm, path, e, m);
            else printf("终点不可达\n");
            continue;
        }

        if (strcmp(cmd, "distance") == 0) {
            int a, b, mid = -1;
            if (scanf("%d %d", &a, &b) != 2) { printf("用法: distance <起> <终> [经停]\n"); continue; }
            int extra = 0;
            // 尝试读第三个数字（经停点）
            // 偷看下一个 token 是否是数字
            int ch = getchar();
            while (ch == ' ' || ch == '\t') ch = getchar();
            if (ch >= '0' && ch <= '9') {
                ungetc(ch, stdin);
                if (scanf("%d", &extra) == 1) mid = extra - 1;
            } else if (ch != '\n' && ch != EOF) {
                ungetc(ch, stdin);
                // 非数字，可能是下一条命令，回退。但这里直接忽略剩余本行。
                while (ch != '\n' && ch != EOF) ch = getchar();
            } else if (ch == '\n') {
                // 无经停
            }

            --a; --b;
            if (a < 0 || a >= (int)cm.g.size() || b < 0 || b >= (int)cm.g.size() ||
                (mid >= 0 && mid >= (int)cm.g.size())) {
                printf("无效地点编号\n"); continue;
            }

            if (mid < 0) {
                Vector<int> path; int e, m;
                if (dijkstra_shortest(cm, a, b, path, e, m)) print_path(cm, path, e, m);
                else printf("终点不可达\n");
            } else {
                // 两段拼接
                Vector<int> p1, p2; int e1, m1, e2, m2;
                if (!dijkstra_shortest(cm, a, mid, p1, e1, m1)) { printf("经停点不可达\n"); continue; }
                if (!dijkstra_shortest(cm, mid, b, p2, e2, m2)) { printf("终点不可达\n"); continue; }
                // 拼接：p1 去掉最后一个（mid），再接 p2
                Vector<int> full;
                for (size_t i = 0; i < p1.size(); ++i) full.push_back(p1[i]);
                for (size_t i = 1; i < p2.size(); ++i) full.push_back(p2[i]);
                print_path(cm, full, e1 + e2, m1 + m2);
            }
            continue;
        }

        if (strcmp(cmd, "close") == 0) {
            int u, v;
            if (scanf("%d %d", &u, &v) != 2) { printf("用法: close <u> <v>\n"); continue; }
            --u; --v;
            if (u < 0 || u >= (int)cm.g.size() || v < 0 || v >= (int)cm.g.size()) {
                printf("无效地点编号\n"); continue;
            }
            int ei = cm.find_edge(u, v);
            if (ei < 0) { printf("该道路不存在\n"); continue; }
            cm.g.close_edge(u, v);
            printf("已封闭 %02d—%02d\n", u + 1, v + 1);
            continue;
        }

        if (strcmp(cmd, "open") == 0) {
            int u, v;
            if (scanf("%d %d", &u, &v) != 2) { printf("用法: open <u> <v>\n"); continue; }
            --u; --v;
            if (u < 0 || u >= (int)cm.g.size() || v < 0 || v >= (int)cm.g.size()) {
                printf("无效地点编号\n"); continue;
            }
            int ei = cm.find_edge(u, v);
            if (ei < 0) { printf("该道路不存在\n"); continue; }
            cm.g.add_edge(u, v, cm.edge_w[ei]);
            printf("已恢复 %02d—%02d\n", u + 1, v + 1);
            continue;
        }

        printf("未知命令: %s\n", cmd);
    }

    return 0;
}
