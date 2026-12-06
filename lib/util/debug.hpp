// @title debug：手元でだけ値を表示する
// @tags 基本, デバッグ
// @usage debug(x, v);  // 手元（-DLOCAL 付きでコンパイル）では標準エラーに「x = 3, v = [1, 2]」と出す。提出時は何もしない
// @complexity 表示する要素数に比例
// @verified
// @author ai-assisted
#pragma once
#include <bits/stdc++.h>

#ifdef LOCAL
namespace debug_detail {
// begin / end が使える型（vector、set、map など）かを調べる。C++17 で動く書き方にしてある
template <class T, class = void>
struct is_iterable : std::false_type {};
template <class T>
struct is_iterable<T, std::void_t<decltype(std::begin(std::declval<const T&>())), decltype(std::end(std::declval<const T&>()))>>
    : std::true_type {};

template <class T>
void print(const T& x);

inline void print(const std::string& s) { std::cerr << '"' << s << '"'; }
inline void print(const char* s) { std::cerr << '"' << s << '"'; }
inline void print(char c) { std::cerr << '\'' << c << '\''; }
inline void print(bool b) { std::cerr << (b ? "true" : "false"); }

template <class A, class B>
void print(const std::pair<A, B>& p) {
    std::cerr << '(';
    print(p.first);
    std::cerr << ", ";
    print(p.second);
    std::cerr << ')';
}

template <class T>
void print(const T& x) {
    if constexpr (is_iterable<T>::value) {
        std::cerr << '[';
        bool first = true;
        for (const auto& e : x) {
            if (!first) std::cerr << ", ";
            first = false;
            print(e);
        }
        std::cerr << ']';
    } else {
        std::cerr << x;
    }
}

inline void show(const char*) { std::cerr << std::endl; }

template <class H, class... T>
void show(const char* names, const H& h, const T&... t) {
    const char* comma = names;
    int depth = 0;
    while (*comma && !(*comma == ',' && depth == 0)) {
        if (*comma == '(' || *comma == '[' || *comma == '{' || *comma == '<') depth++;
        if (*comma == ')' || *comma == ']' || *comma == '}' || *comma == '>') depth--;
        comma++;
    }
    std::cerr.write(names, comma - names) << " = ";
    print(h);
    if (*comma) {
        std::cerr << ", ";
        show(comma + 1 + (comma[1] == ' '), t...);
    } else {
        std::cerr << std::endl;
    }
}
}  // namespace debug_detail
#define debug(...) debug_detail::show(#__VA_ARGS__, __VA_ARGS__)
#else
#define debug(...) ((void)0)
#endif
