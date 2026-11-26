// exp2/main.cpp —— Huffman 文本编解码
// 从字母频数构建 Huffman 树（自编二叉树 + 完全二叉堆优先队列 + 位图）。
// 左分支记 0、右分支记 1，生成码表，完成编码与解码。
//
// 数据（exp/exp2/data/）：
//   training_letters.txt   无表头英文正文，统计 A-Z（转小写）作为建树语料
//   tiny_aaabbc.txt        "aaabbc"，可同时作语料和待编码文本
//   avalon_frequencies.txt 26 行 "字母 频数"，《I Have a Dream》参考频数
//
// 用法（在 DS2026 根目录）：
//   ./exp2                       默认：training_letters.txt 统计频数 + stdin 读待编码文本
//   ./exp2 <语料文件> <待编码文本>   指定语料与待编码文本（语料可为英文正文或 "字母 频数" 表）
//   ./exp2 tiny                  演示：tiny_aaabbc.txt 作语料，编码 aaabbc（9 位）
//   ./exp2 avalon                用《I Have a Dream》参考频数编码 Dream!
//
// 编译：g++ -std=c++11 -O2 main.cpp -I ../../mystl -o exp2.exe

#include <cstdio>
#include <cstring>
#include <string>
#include <cctype>
#include "../../mystl/vector.h"
#include "../../mystl/binary_tree.h"
#include "../../mystl/priority_queue.h"
#include "../../mystl/bitmap.h"

using mystl::Vector;
using mystl::BinaryTree;
using mystl::BinTreeNode;
using mystl::PriorityQueue;
using mystl::Bitmap;

// ---------- 频数统计 ----------
// 只统计 A-Z，统一转小写。返回 26 个字母的频数（下标 0..25 对应 a..z）。
static void count_freq(const std::string& text, long freq[26]) {
    for (int i = 0; i < 26; ++i) freq[i] = 0;
    for (size_t i = 0; i < text.size(); ++i) {
        unsigned char c = (unsigned char)text[i];
        if (c >= 'A' && c <= 'Z') c = (unsigned char)(c - 'A' + 'a');
        if (c >= 'a' && c <= 'z') freq[c - 'a']++;
    }
}

// 读入整个文件
static bool read_all(const char* path, std::string& out) {
    FILE* f = fopen(path, "rb");
    if (!f) return false;
    out.clear();
    char buf[4096];
    size_t n;
    while ((n = fread(buf, 1, sizeof(buf), f)) > 0)
        out.append(buf, n);
    fclose(f);
    return true;
}

// ---------- Huffman 树结点负载 ----------
struct HNode {
    long weight;   // 权重（频数）
    int  letter;   // 叶子结点对应的字母下标 0..25，内部结点为 -1
};

// 优先队列比较规则：权重小者优先；同权时按 letter 小的优先，保证可复现。
struct HNodeCmp {
    bool operator()(const HNode& a, const HNode& b) const {
        if (a.weight != b.weight) return a.weight < b.weight;
        return a.letter < b.letter;
    }
};

// 用 BinTreeNode<HNode> 作为优先队列元素（比较其负载）。
struct TreeCmp {
    bool operator()(BinTreeNode<HNode>* a, BinTreeNode<HNode>* b) const {
        return HNodeCmp()(a->val_, b->val_);
    }
};

// ---------- 从频数数组构建 Huffman 树 ----------
// 返回树根；释放由 BinaryTree 句柄管理。
static BinTreeNode<HNode>* build_huffman(const long freq[26]) {
    PriorityQueue< BinTreeNode<HNode>*, TreeCmp > pq;

    // 频数 > 0 的字母作为初始叶结点
    for (int i = 0; i < 26; ++i) {
        if (freq[i] > 0) {
            BinTreeNode<HNode>* leaf = new BinTreeNode<HNode>();
            leaf->val_.weight = freq[i];
            leaf->val_.letter = i;
            pq.push(leaf);
        }
    }

    // 只有一个叶结点的退化情况：约定该字母编码为 "0"
    if (pq.size() == 1) {
        BinTreeNode<HNode>* only = pq.top();
        pq.pop();
        BinTreeNode<HNode>* root = new BinTreeNode<HNode>();
        root->val_.weight = only->val_.weight;
        root->val_.letter = -1;
        root->left_ = only;
        root->right_ = nullptr;
        return root;
    }

    while (pq.size() > 1) {
        BinTreeNode<HNode>* a = pq.top(); pq.pop();
        BinTreeNode<HNode>* b = pq.top(); pq.pop();
        BinTreeNode<HNode>* parent = new BinTreeNode<HNode>();
        parent->val_.weight = a->val_.weight + b->val_.weight;
        parent->val_.letter = -1;
        parent->left_ = a;
        parent->right_ = b;
        pq.push(parent);
    }
    return pq.top();
}

// ---------- 生成码表（遍历树） ----------
// code[26] 存放每个字母的 0/1 码字（未出现字母为空串）
static void build_code_table(BinTreeNode<HNode>* root, std::string code[26], std::string prefix) {
    if (!root) return;
    if (root->val_.letter >= 0) {
        // 叶结点：如果是整棵树只有一个叶子的退化情形，prefix 为空，约定码字 "0"
        code[root->val_.letter] = prefix.empty() ? "0" : prefix;
        return;
    }
    if (root->left_)  build_code_table(root->left_,  code, prefix + "0");
    if (root->right_) build_code_table(root->right_, code, prefix + "1");
}

// ---------- 编码 ----------
static bool encode(const std::string& text, const std::string code[26],
                   Bitmap& bits, std::string& err) {
    bits.clear();
    for (size_t i = 0; i < text.size(); ++i) {
        unsigned char c = (unsigned char)text[i];
        if (c >= 'A' && c <= 'Z') c = (unsigned char)(c - 'A' + 'a');
        if (c < 'a' || c > 'z') continue; // 非字母跳过（与统计口径一致）
        if (code[c - 'a'].empty()) {
            err = "码表未收录字母 '";
            err += (char)c;
            err += "'";
            return false;
        }
        bits.push_code(code[c - 'a'].c_str());
    }
    return true;
}

// ---------- 解码 ----------
static std::string decode(BinTreeNode<HNode>* root, const Bitmap& bits) {
    // 退化单叶情况：全部位都是 0，直接输出该字母
    if (root->left_ && !root->right_) {
        std::string s;
        char c = (char)('a' + root->left_->val_.letter);
        for (Bitmap::size_type i = 0; i < bits.length(); ++i) s += c;
        return s;
    }
    std::string out;
    BinTreeNode<HNode>* cur = root;
    for (Bitmap::size_type i = 0; i < bits.length(); ++i) {
        int b = bits.bit(i);
        cur = (b == 0) ? cur->left_ : cur->right_;
        if (cur->val_.letter >= 0) {
            out += (char)('a' + cur->val_.letter);
            cur = root;
        }
    }
    return out;
}

// ---------- 释放树 ----------
static void free_tree(BinTreeNode<HNode>* n) {
    if (!n) return;
    free_tree(n->left_);
    free_tree(n->right_);
    delete n;
}

// 读入语料频数：若文件每行形如 "字母 频数"（如 avalon_frequencies.txt）则直接读频数，
// 否则按英文正文统计 A-Z 频数。
static bool load_freq(const char* path, long freq[26]) {
    for (int i = 0; i < 26; ++i) freq[i] = 0;
    std::string content;
    if (!read_all(path, content)) return false;

    // 判断是否为 "字母 频数" 行格式：逐行尝试 fscanf 风格解析
    FILE* f = fopen(path, "rb");
    if (!f) return false;
    // 先探测：读第一行，若包含两个字段且第一个是单个字母，则按频数表解析
    // 简单起见：逐行用 sscanf 解析 "c n"；若全文件都能这样解析，则按频数表。
    char line[128];
    bool is_freq_table = true;
    long tmp[26];
    for (int i = 0; i < 26; ++i) tmp[i] = 0;
    int parsed = 0;
    while (fgets(line, sizeof(line), f)) {
        // 去掉末尾换行
        size_t L = strlen(line);
        while (L > 0 && (line[L-1]=='\n'||line[L-1]=='\r')) line[--L] = 0;
        if (L == 0) continue;
        char c; long n;
        if (sscanf(line, " %c %ld", &c, &n) == 2 && c >= 'a' && c <= 'z') {
            tmp[c - 'a'] += n;
            ++parsed;
        } else {
            is_freq_table = false;
            break;
        }
    }
    fclose(f);

    if (is_freq_table && parsed > 0) {
        for (int i = 0; i < 26; ++i) freq[i] = tmp[i];
        return true;
    }
    // 否则按英文正文统计
    count_freq(content, freq);
    return true;
}

int main(int argc, char** argv) {
    // 用法：
    //   ./exp2                         默认：training_letters.txt 统计频数 + stdin 读待编码文本
    //   ./exp2 <语料文件> <待编码文本>   指定语料文件与待编码文本
    //   ./exp2 tiny                    等价于 ./exp2 exp/exp2/data/tiny_aaabbc.txt aaabbc
    const char* corpus_path = "exp/exp2/data/training_letters.txt";
    std::string plain;
    char line[4096];

    if (argc >= 3) {
        corpus_path = argv[1];
        plain = argv[2];
    } else if (argc == 2 && strcmp(argv[1], "tiny") == 0) {
        corpus_path = "exp/exp2/data/tiny_aaabbc.txt";
        plain = "aaabbc";
    } else if (argc == 2 && strcmp(argv[1], "avalon") == 0) {
        corpus_path = "exp/exp2/data/avalon_frequencies.txt";
        plain = "Dream!";
    } else {
        // 默认：stdin 读待编码文本
        if (fgets(line, sizeof(line), stdin)) {
            plain = line;
            while (!plain.empty() && (plain[plain.size()-1]=='\n'||plain[plain.size()-1]=='\r'))
                plain.erase(plain.size() - 1);
        }
    }

    long freq[26];
    if (!load_freq(corpus_path, freq)) {
        printf("错误：找不到语料文件 %s\n", corpus_path);
        return 1;
    }

    // 输出频数（验收要求：展示从英文正文统计频数的结果）
    for (int i = 0; i < 26; ++i)
        if (freq[i] > 0) printf("%c %ld\n", 'a' + i, freq[i]);

    // 建 Huffman 树 + 码表
    BinTreeNode<HNode>* root = build_huffman(freq);
    std::string code[26];
    build_code_table(root, code, "");

    // 输出码表：每行 "字母 频数 码字"
    for (int i = 0; i < 26; ++i)
        if (freq[i] > 0) printf("%c %ld %s\n", 'a' + i, freq[i], code[i].c_str());

    // 编码 + 解码
    Bitmap bits;
    std::string err;
    if (!encode(plain, code, bits, err)) {
        printf("%s\n", err.c_str());
    } else {
        for (Bitmap::size_type i = 0; i < bits.length(); ++i) printf("%d", bits.bit(i));
        printf("\n");
        printf("%zu\n", bits.length());
        printf("%s\n", decode(root, bits).c_str());
    }

    free_tree(root);
    return 0;
}

