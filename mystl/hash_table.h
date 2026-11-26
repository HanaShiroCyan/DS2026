// mystl/hash_table.h
// 自编散列表（哈希表，链地址法，开放寻址可选由桶内链表实现）。
// 覆盖任务书"字典（散列表）"结构。键为字符串，值为 T。
#ifndef MYSTL_HASH_TABLE_H
#define MYSTL_HASH_TABLE_H

#include <cstddef>
#include <string>
#include "vector.h"
#include "list.h"

namespace mystl {

class HashTable {
public:
    using size_type = std::size_t;

    // 桶内元素：键值对
    struct Entry {
        std::string key;
        int val;
        Entry() : key(), val(0) {}
        Entry(const std::string& k, int v) : key(k), val(v) {}
    };

    explicit HashTable(size_type cap = 101) : buckets_(cap), size_(0) {}

    // 简单散列函数（多项式滚动哈希）
    static size_type hash(const std::string& key) {
        size_type h = 0;
        for (size_type i = 0; i < key.size(); ++i)
            h = h * 131 + (unsigned char)key[i];
        return h;
    }

    size_type size() const { return size_; }
    bool empty() const { return size_ == 0; }

    // 插入或更新键，返回是否为新插入
    bool insert(const std::string& key, int val) {
        size_type b = hash(key) % buckets_.size();
        List<Entry>& bucket = buckets_[b];
        for (List<Entry>::Node* p = bucket.begin(); p != bucket.end(); p = p->next) {
            if (p->val.key == key) { p->val.val = val; return false; }
        }
        bucket.push_back(Entry(key, val));
        ++size_;
        return true;
    }

    // 查找键，成功返回 true 并回填 val
    bool find(const std::string& key, int& val) const {
        size_type b = hash(key) % buckets_.size();
        const List<Entry>& bucket = buckets_[b];
        for (const List<Entry>::Node* p = bucket.begin(); p != bucket.end(); p = p->next) {
            if (p->val.key == key) { val = p->val.val; return true; }
        }
        return false;
    }

    // 删除键，成功返回 true
    bool erase(const std::string& key) {
        size_type b = hash(key) % buckets_.size();
        List<Entry>& bucket = buckets_[b];
        for (List<Entry>::Node* p = bucket.begin(); p != bucket.end(); p = p->next) {
            if (p->val.key == key) { bucket.erase(p); --size_; return true; }
        }
        return false;
    }

    size_type bucket_count() const { return buckets_.size(); }

private:
    Vector< List<Entry> > buckets_;
    size_type size_;
};

} // namespace mystl

#endif // MYSTL_HASH_TABLE_H
