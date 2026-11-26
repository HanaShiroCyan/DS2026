// exp1/main.cpp —— 表达式计算器
// 用两个自编栈（操作数栈 + 运算符栈）实现中缀表达式求值。
// 支持：多位数、小数、空格、括号、二元 + - * /，以及一元正负号（选做）。
// 错误处理：除零、括号不匹配、缺操作数、非法字符。
//
// 说明：
//  - 运算符优先级：+ - 为 1，* / 为 2，一元 +/- 为 3。
//  - 结合性：二元 + - * / 均左结合；一元符右结合。
//  - 算法采用“双栈 + 优先级比较”的标准做法（shunting-yard 变体）。
//
// 编译：g++ -std=c++11 -O2 main.cpp -I ../../mystl -o exp1.exe
// 运行：./exp1.exe  （从 DS2026 根目录，读取 exp/exp1/data/expressions.txt）

#include <cstdio>
#include <cstring>
#include <string>
#include <cctype>
#include <cmath>
#include "../../mystl/vector.h"
#include "../../mystl/stack.h"

using mystl::Stack;

// ---------- 词法单元 ----------
enum TokType { TOK_NUM, TOK_OP, TOK_LP, TOK_RP, TOK_END, TOK_ERR };

struct Token {
    TokType type;
    double num;      // TOK_NUM 时有效
    char   op;       // TOK_OP 时有效：+ - * / 以及一元标记
    bool   unary;    // 是否为一元正/负号
};

// ---------- 词法分析器 ----------
class Lexer {
public:
    explicit Lexer(const std::string& s) : s_(s), i_(0), n_(s.size()) {}

    Token next() {
        Token t;
        t.type = TOK_ERR; t.num = 0; t.op = 0; t.unary = false;

        // 跳过空格
        while (i_ < n_ && s_[i_] == ' ') ++i_;

        if (i_ >= n_) { t.type = TOK_END; return t; }

        char c = s_[i_];

        // 数字（含小数）
        if (isdigit((unsigned char)c) || c == '.') {
            int start = i_;
            bool has_dot = false;
            while (i_ < n_) {
                char d = s_[i_];
                if (isdigit((unsigned char)d)) { ++i_; continue; }
                if (d == '.' && !has_dot) { has_dot = true; ++i_; continue; }
                break;
            }
            std::string numstr = s_.substr(start, i_ - start);
            t.type = TOK_NUM;
            t.num = atof(numstr.c_str());
            return t;
        }

        // 括号与运算符
        if (c == '(') { ++i_; t.type = TOK_LP; return t; }
        if (c == ')') { ++i_; t.type = TOK_RP; return t; }
        if (c == '+' || c == '-' || c == '*' || c == '/') {
            ++i_;
            t.type = TOK_OP;
            t.op = c;
            return t;
        }

        // 非法字符
        ++i_;
        return t; // TOK_ERR
    }

private:
    const std::string& s_;
    int i_;
    int n_;
};

// ---------- 求值器 ----------
class Evaluator {
public:
    // 返回 0 表示成功，返回值放入 result；非 0 表示出错，errmsg 给出中文原因。
    bool eval(const std::string& expr, double& result, std::string& errmsg) {
        Lexer lex(expr);

        op_stack_.clear();
        num_stack_.clear();

        bool expect_operand = true; // 当前位置是否期待操作数（用于识别一元符）
        int  pending_rp = 0;        // 尚未闭合的括号数（简化括号匹配判断）

        for (;;) {
            Token t = lex.next();

            if (t.type == TOK_ERR) {
                errmsg = "非法字符";
                return false;
            }

            if (t.type == TOK_NUM) {
                num_stack_.push(t.num);
                expect_operand = false;
                continue;
            }

            if (t.type == TOK_LP) {
                op_stack_.push(make_op('(', 0, false));
                expect_operand = true;
                ++pending_rp;
                continue;
            }

            if (t.type == TOK_RP) {
                if (pending_rp <= 0) {
                    errmsg = "括号不匹配";
                    return false;
                }
                --pending_rp;
                // 归约直到遇到 '('
                if (!reduce_until_lparen(errmsg)) return false;
                continue;
            }

            if (t.type == TOK_OP) {
                char op = t.op;
                bool unary = false;
                if ((op == '+' || op == '-') && expect_operand) {
                    unary = true; // 一元正/负号
                }
                // 若期待操作数但遇到 * /，或非一元符却缺操作数 -> 语法错误
                if ((op == '*' || op == '/') && expect_operand) {
                    errmsg = "缺操作数";
                    return false;
                }
                // 一元符或二元符入栈前，先按优先级归约
                int prec = (unary ? 3 : (op == '*' || op == '/' ? 2 : 1));
                // 左结合：当前运算符优先级 <= 栈顶时，先把栈顶运算掉
                while (!op_stack_.empty()) {
                    const OpRec& top = op_stack_.top();
                    if (top.ch == '(') break;
                    // 一元符右结合：遇到同优先级的也先算？这里对一元符用右结合：
                    // 只有当前优先级 < 栈顶时才归约；等于时（左结合二元符）归约。
                    if (top.prec > prec || (top.prec == prec && !unary)) {
                        if (!apply_top(errmsg)) return false;
                    } else {
                        break;
                    }
                }
                op_stack_.push(make_op(op, prec, unary));
                expect_operand = (unary ? true : true); // 一元符后仍期待操作数；二元符后也期待
                // 注意：一元负号后面期待的是操作数，二元符后面也期待操作数，
                // 故统一 expect_operand = true。
                continue;
            }

            if (t.type == TOK_END) break;
        }

        // 结尾：若期待操作数（说明末尾是运算符或缺东西）-> 缺操作数
        // 判断依据：最后一个有效 token 是否为运算符。用栈状态辅助：
        // 先归约所有剩余运算符
        while (!op_stack_.empty()) {
            const OpRec& top = op_stack_.top();
            if (top.ch == '(') {
                errmsg = "括号不匹配";
                return false;
            }
            if (!apply_top(errmsg)) return false;
        }

        if (num_stack_.size() != 1) {
            errmsg = "缺操作数";
            return false;
        }

        result = num_stack_.top();
        return true;
    }

private:
    struct OpRec {
        char ch;
        int  prec;
        bool unary;
    };

    static OpRec make_op(char ch, int prec, bool unary) {
        OpRec r; r.ch = ch; r.prec = prec; r.unary = unary; return r;
    }

    // 归约直到遇到 '('
    bool reduce_until_lparen(std::string& errmsg) {
        bool found = false;
        while (!op_stack_.empty()) {
            const OpRec& top = op_stack_.top();
            if (top.ch == '(') { op_stack_.pop(); found = true; break; }
            if (!apply_top(errmsg)) return false;
        }
        if (!found) { errmsg = "括号不匹配"; return false; }
        return true;
    }

    // 弹出栈顶运算符并执行
    bool apply_top(std::string& errmsg) {
        if (op_stack_.empty()) return true;
        OpRec rec = op_stack_.top();
        op_stack_.pop();

        if (rec.unary) {
            if (num_stack_.empty()) { errmsg = "缺操作数"; return false; }
            double a = num_stack_.top(); num_stack_.pop();
            num_stack_.push(rec.ch == '-' ? -a : a);
            return true;
        }

        // 二元
        if (num_stack_.size() < 2) { errmsg = "缺操作数"; return false; }
        double b = num_stack_.top(); num_stack_.pop();
        double a = num_stack_.top(); num_stack_.pop();
        switch (rec.ch) {
            case '+': num_stack_.push(a + b); break;
            case '-': num_stack_.push(a - b); break;
            case '*': num_stack_.push(a * b); break;
            case '/':
                if (fabs(b) < 1e-12) { errmsg = "除零错误"; return false; }
                num_stack_.push(a / b);
                break;
            default: errmsg = "未知运算符"; return false;
        }
        return true;
    }

    Stack<OpRec> op_stack_;
    Stack<double> num_stack_;
};

// ---------- 输出：把 double 转成整洁的字符串（整数不带小数） ----------
static std::string fmt(double v) {
    char buf[64];
    if (fabs(v - (long long)v) < 1e-9) {
        snprintf(buf, sizeof(buf), "%lld", (long long)v);
    } else {
        snprintf(buf, sizeof(buf), "%g", v);
    }
    return std::string(buf);
}

int main() {
    // 从 exp/exp1/data/expressions.txt 逐行读取（也可交互）
    FILE* f = fopen("exp/exp1/data/expressions.txt", "r");
    if (!f) {
        // 若找不到，尝试交互模式
        printf("未找到 exp/exp1/data/expressions.txt，进入交互模式（每行一条表达式，Ctrl+Z 结束）：\n");
        char line[1024];
        Evaluator ev;
        while (fgets(line, sizeof(line), stdin)) {
            std::string s(line);
            while (!s.empty() && (s[s.size()-1] == '\n' || s[s.size()-1] == '\r'))
                s.erase(s.size() - 1);
            if (s.empty()) continue;
            double r; std::string err;
            if (ev.eval(s, r, err)) printf("%s = %s\n", s.c_str(), fmt(r).c_str());
            else printf("%s -> %s\n", s.c_str(), err.c_str());
        }
        return 0;
    }

    char line[1024];
    Evaluator ev;
    while (fgets(line, sizeof(line), f)) {
        std::string s(line);
        while (!s.empty() && (s[s.size()-1] == '\n' || s[s.size()-1] == '\r'))
            s.erase(s.size() - 1);
        if (s.empty()) continue;
        double r; std::string err;
        if (ev.eval(s, r, err)) printf("%s\n", fmt(r).c_str());
        else printf("%s\n", err.c_str());
    }
    fclose(f);
    return 0;
}
