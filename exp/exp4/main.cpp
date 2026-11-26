// exp4/main.cpp —— 百万条计量检测记录排序
// 在自编向量上实现希尔、快速、归并、堆排序，按绝对误差升序导出完整清单，
// 统计 P50/P95/P99、最大绝对误差和超差数（|误差|>100）。
// 并在 1 万条三种输入上额外运行直接插入排序，解释希尔的分组插入效果。
//
// 数据（exp/exp4/data/）：
//   readings_demo.txt  8 条希尔排序试例
//   benchmark/         九份必做基准（3 规模 × 3 排列）
//   external/          外部排序选做数据（本实验不处理，仅展示入口说明）
//
// 编译：g++ -std=c++11 -O2 main.cpp -I ../../mystl -o exp4.exe
// 运行：./exp4.exe

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <ctime>
#include <cmath>
#include <algorithm>
#include "../../mystl/vector.h"
#include "sort.h"

using mystl::Vector;
using sorting::Record;
using sorting::Counters;
using sorting::ByAbsErr;

// ---------- 读取记录文件 ----------
static bool load_records(const char* path, Vector<Record>& out, int& n_out) {
    FILE* f = fopen(path, "r");
    if (!f) return false;
    int n;
    if (fscanf(f, "%d", &n) != 1) { fclose(f); return false; }
    out.resize(n);
    for (int i = 0; i < n; ++i) {
        int id, st, err;
        if (fscanf(f, "%d %d %d", &id, &st, &err) != 3) { fclose(f); return false; }
        out[i].id = id;
        out[i].station = st;
        out[i].err = err;
    }
    fclose(f);
    n_out = n;
    return true;
}

// ---------- 校验排序正确性（按绝对误差非递减） ----------
static bool verify_sorted(const Vector<Record>& a) {
    for (size_t i = 1; i < a.size(); ++i)
        if (ByAbsErr::key(a[i - 1]) > ByAbsErr::key(a[i])) return false;
    return true;
}

// ---------- 最近秩法分位数：第 ceil(p*n) 项（位置从 1 起） ----------
static int percentile(const Vector<Record>& a, double p) {
    int n = (int)a.size();
    long long idx = (long long)ceil(p * n); // 1-based 位置
    if (idx < 1) idx = 1;
    if (idx > n) idx = n;
    return ByAbsErr::key(a[(size_t)(idx - 1)]);
}

// ---------- 统计并输出汇总 ----------
struct Summary {
    int p50, p95, p99, maxv, out;
};

static Summary compute_summary(const Vector<Record>& a) {
    Summary s;
    s.p50 = percentile(a, 0.50);
    s.p95 = percentile(a, 0.95);
    s.p99 = percentile(a, 0.99);
    s.maxv = ByAbsErr::key(a.back());
    s.out = 0;
    for (size_t i = 0; i < a.size(); ++i)
        if (ByAbsErr::key(a[i]) > 100) ++s.out;
    return s;
}

static void print_summary(const Summary& s) {
    printf("P50=%d、P95=%d、P99=%d、MAX=%d、OUT=%d\n",
           s.p50, s.p95, s.p99, s.maxv, s.out);
}

// ---------- 计时（毫秒） ----------
static double now_ms() {
    return (double)clock() * 1000.0 / CLOCKS_PER_SEC;
}

// ---------- 排序函数指针类型 ----------
typedef void (*SortFn)(Vector<Record>&, Counters&);

struct SortEntry {
    const char* name;
    SortFn fn;
};

// 四种必做算法
static SortEntry algorithms[4] = {
    { "希尔排序", sorting::shell_sort },
    { "快速排序", sorting::quick_sort },
    { "归并排序", sorting::merge_sort },
    { "堆排序",   sorting::heap_sort  },
};

// ---------- 对一份数据运行四种算法，各自计时取中位数（3 次） ----------
static void run_benchmark(const char* path) {
    Vector<Record> original;
    int n = 0;
    if (!load_records(path, original, n)) {
        printf("读取失败: %s\n", path);
        return;
    }
    printf("%s %d\n", path, n);

    for (int ai = 0; ai < 4; ++ai) {
        double times[3];
        long long cmp = 0, mov = 0;
        bool ok = true;

        for (int rep = 0; rep < 3; ++rep) {
            // 从同一原始序列副本开始
            Vector<Record> a(original);
            Counters c;
            double t0 = now_ms();
            algorithms[ai].fn(a, c);
            double t1 = now_ms();
            times[rep] = t1 - t0;
            cmp = c.cmp;
            mov = c.move;
            if (!verify_sorted(a)) ok = false;
        }
        // 取中位数
        std::sort(times, times + 3);
        double median = times[1];

        printf("%s 时间=%.3f ms 比较=%lld 搬移=%lld %s\n",
               algorithms[ai].name, median, cmp, mov, ok ? "OK" : "FAIL");
    }
}

// ---------- 直接插入排序 vs 希尔排序（1 万条三种输入） ----------
static void run_insertion_comparison(const char* path) {
    Vector<Record> original;
    int n = 0;
    if (!load_records(path, original, n)) {
        printf("读取失败: %s\n", path);
        return;
    }
    printf("%s %d\n", path, n);

    {
        Vector<Record> a(original);
        Counters c;
        double t0 = now_ms();
        sorting::insertion_sort(a, c);
        double t1 = now_ms();
        printf("直接插入 时间=%.3f ms 比较=%lld 搬移=%lld %s\n",
               t1 - t0, c.cmp, c.move, verify_sorted(a) ? "OK" : "FAIL");
    }
    {
        Vector<Record> a(original);
        Counters c;
        double t0 = now_ms();
        sorting::shell_sort(a, c);
        double t1 = now_ms();
        printf("希尔排序 时间=%.3f ms 比较=%lld 搬移=%lld %s\n",
               t1 - t0, c.cmp, c.move, verify_sorted(a) ? "OK" : "FAIL");
    }
}

// ---------- 导出排序清单到文件 ----------
static bool export_sorted(const char* in_path, const char* out_path) {
    Vector<Record> a;
    int n = 0;
    if (!load_records(in_path, a, n)) return false;
    Counters c;
    sorting::shell_sort(a, c); // 用任意一种算法排序即可
    FILE* f = fopen(out_path, "w");
    if (!f) return false;
    fprintf(f, "%d\n", n);
    for (int i = 0; i < n; ++i)
        fprintf(f, "%d %d %d\n", a[i].id, a[i].station, a[i].err);
    fclose(f);
    return true;
}

int main() {
    // ===== 演示：8 条记录的希尔排序（对齐任务书演示案例）=====
    Vector<Record> demo;
    int n = 0;
    load_records("exp/exp4/data/readings_demo.txt", demo, n);

    // 生成增量序列 2^k-1（从大到小：7,3,1）
    Vector<int> gap_list;
    for (int g = 1; g < n; g = 2 * g + 1) gap_list.push_back(g);

    Vector<Record> a(demo);
    for (int gi = (int)gap_list.size() - 1; gi >= 0; --gi) {
        int gap = gap_list[gi];
        for (int i = gap; i < n; ++i) {
            Record key = a[i];
            int j = i - gap;
            while (j >= 0 && ByAbsErr::key(a[j]) > ByAbsErr::key(key)) {
                a[j + gap] = a[j];
                j -= gap;
            }
            a[j + gap] = key;
        }
        printf("增量 %d 后为", gap);
        for (int i = 0; i < n; ++i) printf(" %d", ByAbsErr::key(a[i]));
        printf("\n");
    }

    // 8 条小样统计（对齐约定示例 P50=4、P95=8、P99=8、MAX=8、OUT=0）
    Summary ds = compute_summary(a);
    print_summary(ds);

    // ===== 导出完整清单 sorted.txt =====
    export_sorted("exp/exp4/data/readings_demo.txt", "exp/exp4/data/sorted.txt");

    // ===== 九份基准（四种算法）=====
    const char* bench_files[9] = {
        "exp/exp4/data/benchmark/random_10000.txt",
        "exp/exp4/data/benchmark/nearly_sorted_10000.txt",
        "exp/exp4/data/benchmark/by_station_10000.txt",
        "exp/exp4/data/benchmark/random_100000.txt",
        "exp/exp4/data/benchmark/nearly_sorted_100000.txt",
        "exp/exp4/data/benchmark/by_station_100000.txt",
        "exp/exp4/data/benchmark/random_1000000.txt",
        "exp/exp4/data/benchmark/nearly_sorted_1000000.txt",
        "exp/exp4/data/benchmark/by_station_1000000.txt",
    };
    for (int i = 0; i < 9; ++i)
        run_benchmark(bench_files[i]);

    // ===== 直接插入 vs 希尔（1 万条三种输入）=====
    const char* ins_files[3] = {
        "exp/exp4/data/benchmark/random_10000.txt",
        "exp/exp4/data/benchmark/nearly_sorted_10000.txt",
        "exp/exp4/data/benchmark/by_station_10000.txt",
    };
    for (int i = 0; i < 3; ++i)
        run_insertion_comparison(ins_files[i]);

    // ===== 100 万条统计（对齐 expected_summary.txt）=====
    {
        Vector<Record> big;
        int bn = 0;
        if (load_records("exp/exp4/data/benchmark/random_1000000.txt", big, bn)) {
            Counters c;
            sorting::quick_sort(big, c);
            Summary s = compute_summary(big);
            print_summary(s);
        }
    }

    return 0;
}
