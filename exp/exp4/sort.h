// exp4/sort.h —— 在自编向量上实现的排序算法
// 包含：直接插入排序、希尔排序（2^k-1 增量）、快速排序、归并排序、堆排序。
// 所有算法按“关键值”排序记录，比较与搬移次数可统计。
//
// 记录定义：编号 id、工位 station、带符号误差 err；排序键为绝对误差 |err|。
// 绝对误差相同者允许任意相对次序（稳定性不要求）。
#ifndef EXP4_SORT_H
#define EXP4_SORT_H

#include "../../mystl/vector.h"

namespace sorting {

// ---------- 记录 ----------
struct Record {
    int id;       // 唯一编号 1..n
    int station;  // 工位 1..64
    int err;      // 带符号误差 μm
};

// 比较器：按绝对误差升序
struct ByAbsErr {
    static int key(const Record& r) {
        int a = r.err;
        return a < 0 ? -a : a;
    }
    bool operator()(const Record& a, const Record& b) const {
        return key(a) < key(b);
    }
};

// 统计计数器：比较次数、搬移次数
struct Counters {
    long long cmp;   // 比较次数
    long long move;  // 记录搬移/写入次数
    Counters() : cmp(0), move(0) {}
    void reset() { cmp = 0; move = 0; }
};

// ---------- 直接插入排序 ----------
inline void insertion_sort(mystl::Vector<Record>& a, Counters& c) {
    int n = (int)a.size();
    for (int i = 1; i < n; ++i) {
        Record key = a[i];
        int j = i - 1;
        while (j >= 0) {
            ++c.cmp;
            if (ByAbsErr::key(a[j]) > ByAbsErr::key(key)) {
                a[j + 1] = a[j];
                ++c.move;
                --j;
            } else break;
        }
        a[j + 1] = key;
        ++c.move;
    }
}

// ---------- 希尔排序（增量序列 2^k - 1） ----------
inline void shell_sort(mystl::Vector<Record>& a, Counters& c) {
    int n = (int)a.size();
    // 生成增量序列：1, 3, 7, 15, ...（2^k - 1），从大到小
    mystl::Vector<int> gaps;
    for (int g = 1; g < n; g = 2 * g + 1) gaps.push_back(g);
    for (int gi = (int)gaps.size() - 1; gi >= 0; --gi) {
        int gap = gaps[gi];
        for (int i = gap; i < n; ++i) {
            Record key = a[i];
            int j = i - gap;
            while (j >= 0) {
                ++c.cmp;
                if (ByAbsErr::key(a[j]) > ByAbsErr::key(key)) {
                    a[j + gap] = a[j];
                    ++c.move;
                    j -= gap;
                } else break;
            }
            a[j + gap] = key;
            ++c.move;
        }
    }
}

// ---------- 快速排序（三数取中 + 双指针划分，递归） ----------
namespace detail {

// 三数取中：比较 a[lo], a[mid], a[hi] 的键，返回中位键对应下标
inline int median_of_three(mystl::Vector<Record>& a, int lo, int hi, Counters& c) {
    int mid = lo + (hi - lo) / 2;
    int klo = ByAbsErr::key(a[lo]);
    int kmid = ByAbsErr::key(a[mid]);
    int khi = ByAbsErr::key(a[hi]);
    ++c.cmp;
    if (klo < kmid) {
        ++c.cmp;
        if (kmid < khi) return mid;
        ++c.cmp;
        return (klo < khi) ? hi : lo;
    } else {
        ++c.cmp;
        if (klo < khi) return lo;
        ++c.cmp;
        return (kmid < khi) ? hi : mid;
    }
}

inline void qsort_impl(mystl::Vector<Record>& a, int lo, int hi, Counters& c) {
    while (lo < hi) {
        int p = median_of_three(a, lo, hi, c);
        // 将 pivot 放到最右端
        if (p != hi) { Record t = a[p]; a[p] = a[hi]; a[hi] = t; ++c.move; }
        int pk = ByAbsErr::key(a[hi]);

        int i = lo;
        int j = hi - 1;
        for (;;) {
            while (i <= j) { ++c.cmp; if (ByAbsErr::key(a[i]) < pk) ++i; else break; }
            while (i <= j) { ++c.cmp; if (ByAbsErr::key(a[j]) > pk) --j; else break; }
            if (i >= j) break;
            Record t = a[i]; a[i] = a[j]; a[j] = t; ++c.move;
            ++i; --j;
        }
        // 将 pivot 放回 i 处
        Record t = a[i]; a[i] = a[hi]; a[hi] = t; ++c.move;

        // 先递归较小的分区，较大的用尾递归（循环）处理
        if (i - lo < hi - i) {
            qsort_impl(a, lo, i - 1, c);
            lo = i + 1;
        } else {
            qsort_impl(a, i + 1, hi, c);
            hi = i - 1;
        }
    }
}
} // namespace detail

inline void quick_sort(mystl::Vector<Record>& a, Counters& c) {
    int n = (int)a.size();
    if (n < 2) return;
    detail::qsort_impl(a, 0, n - 1, c);
}

// ---------- 归并排序（自顶向下，非原地辅助数组） ----------
namespace detail {
inline void merge(mystl::Vector<Record>& a, mystl::Vector<Record>& tmp,
                  int lo, int mid, int hi, Counters& c) {
    int i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        ++c.cmp;
        if (ByAbsErr::key(a[i]) <= ByAbsErr::key(a[j])) {
            tmp[k++] = a[i++];
        } else {
            tmp[k++] = a[j++];
        }
        ++c.move;
    }
    while (i <= mid) { tmp[k++] = a[i++]; ++c.move; }
    while (j <= hi)  { tmp[k++] = a[j++]; ++c.move; }
    for (int x = lo; x <= hi; ++x) { a[x] = tmp[x]; ++c.move; }
}

inline void msort_impl(mystl::Vector<Record>& a, mystl::Vector<Record>& tmp,
                       int lo, int hi, Counters& c) {
    if (lo >= hi) return;
    int mid = lo + (hi - lo) / 2;
    msort_impl(a, tmp, lo, mid, c);
    msort_impl(a, tmp, mid + 1, hi, c);
    merge(a, tmp, lo, mid, hi, c);
}
} // namespace detail

inline void merge_sort(mystl::Vector<Record>& a, Counters& c) {
    int n = (int)a.size();
    if (n < 2) return;
    mystl::Vector<Record> tmp(n);
    detail::msort_impl(a, tmp, 0, n - 1, c);
}

// ---------- 堆排序（大顶堆，就地） ----------
namespace detail {
inline void heap_sift_down(mystl::Vector<Record>& a, int n, int i, Counters& c) {
    for (;;) {
        int l = 2 * i + 1, r = 2 * i + 2, m = i;
        if (l < n) { ++c.cmp; if (ByAbsErr::key(a[l]) > ByAbsErr::key(a[m])) m = l; }
        if (r < n) { ++c.cmp; if (ByAbsErr::key(a[r]) > ByAbsErr::key(a[m])) m = r; }
        if (m == i) break;
        Record t = a[i]; a[i] = a[m]; a[m] = t; ++c.move;
        i = m;
    }
}
} // namespace detail

inline void heap_sort(mystl::Vector<Record>& a, Counters& c) {
    int n = (int)a.size();
    if (n < 2) return;
    // 建堆
    for (int i = n / 2 - 1; i >= 0; --i)
        detail::heap_sift_down(a, n, i, c);
    // 依次取出堆顶
    for (int end = n - 1; end > 0; --end) {
        Record t = a[0]; a[0] = a[end]; a[end] = t; ++c.move;
        detail::heap_sift_down(a, end, 0, c);
    }
}

} // namespace sorting

#endif // EXP4_SORT_H
