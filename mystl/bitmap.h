// mystl/bitmap.h
// 自编位图（位串），用 unsigned 数组按位存储，记录有效位数。
// 用于 exp2 表示 Huffman 编码位串。
#ifndef MYSTL_BITMAP_H
#define MYSTL_BITMAP_H

#include <cstddef>

namespace mystl {

class Bitmap {
public:
    using size_type = std::size_t;
    using word_type = unsigned int;

    Bitmap() : bits_(nullptr), nwords_(0), length_(0) {}

    ~Bitmap() { delete[] bits_; }

    size_type length() const { return length_; }   // 有效位数
    bool empty() const { return length_ == 0; }

    void clear() { length_ = 0; }

    void reserve(size_type nbits) {
        size_type need = (nbits + 31) / 32;
        if (need <= nwords_) return;
        word_type* nb = new word_type[need];
        for (size_type i = 0; i < nwords_; ++i) nb[i] = bits_[i];
        for (size_type i = nwords_; i < need; ++i) nb[i] = 0;
        delete[] bits_;
        bits_ = nb;
        nwords_ = need;
    }

    // 追加一位（0 或 1）
    void push_bit(int b) {
        size_type idx = length_ / 32;
        size_type off = length_ % 32;
        if (idx >= nwords_) reserve(length_ + 1);
        if (b) bits_[idx] |= (1u << off);
        else   bits_[idx] &= ~(1u << off);
        ++length_;
    }

    // 读取第 i 位（从 0 开始）
    int bit(size_type i) const {
        size_type idx = i / 32;
        size_type off = i % 32;
        return (bits_[idx] >> off) & 1u;
    }

    // 追加一个编码码字（用 0/1 字符串表示）
    void push_code(const char* code) {
        for (const char* p = code; *p; ++p)
            push_bit(*p == '1' ? 1 : 0);
    }

private:
    word_type* bits_;
    size_type nwords_;   // 已分配的字数
    size_type length_;   // 有效位数
};

} // namespace mystl

#endif // MYSTL_BITMAP_H
