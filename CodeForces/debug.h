#pragma once
#include <bits/stdc++.h>
using namespace std;

#ifndef ONLINE_JUDGE
#define dbg(...) cerr << "[" << #__VA_ARGS__ << "] = ", debug_out(__VA_ARGS__)
#else
#define dbg(...)
#endif

inline void debug_out() { cerr << '\n'; }

// 1. Explicit definitions for all primitive types
inline void __print(int x) { cerr << x; }
inline void __print(long x) { cerr << x; }
inline void __print(long long x) { cerr << x; }
inline void __print(unsigned x) { cerr << x; }
inline void __print(unsigned long x) { cerr << x; }
inline void __print(unsigned long long x) { cerr << x; }
inline void __print(float x) { cerr << x; }
inline void __print(double x) { cerr << x; }
inline void __print(long double x) { cerr << x; }
inline void __print(char x) { cerr << '\'' << x << '\''; }
inline void __print(const char *x) { cerr << '"' << x << '"'; }
inline void __print(const string &x) { cerr << '"' << x << '"'; }
inline void __print(bool x) { cerr << (x ? "true" : "false"); }

// 2. Forward declarations for nested structures
template <typename T, typename U> void __print(const pair<T, U> &p);
template <typename... Args> void __print(const tuple<Args...> &t);
template <typename T> void __print(T *ptr);
template <typename T> void __print(const stack<T> &s);
template <typename T> void __print(const queue<T> &q);
template <typename T, typename C, typename Comp> void __print(const priority_queue<T, C, Comp> &pq);
template <size_t N> void __print(const bitset<N> &b);
template <typename T> void __print(const optional<T> &opt);
template <typename... Args> void __print(const variant<Args...> &v);
template <typename T> void __print(const T &x); // Catch-all for containers

// 3. Implementations for specific adapters and utilities
template <typename T, typename U>
void __print(const pair<T, U> &p) {
    cerr << '('; __print(p.first); cerr << ", "; __print(p.second); cerr << ')';
}

template <typename T, size_t... Is>
void print_tuple(const T &t, index_sequence<Is...>) {
    cerr << '(';
    ((cerr << (Is == 0 ? "" : ", "), __print(get<Is>(t))), ...);
    cerr << ')';
}
template <typename... Args>
void __print(const tuple<Args...> &t) {
    print_tuple(t, index_sequence_for<Args...>{});
}

template <typename T>
void __print(T *ptr) {
    if (ptr) { cerr << "*("; __print(*ptr); cerr << ")"; } else cerr << "null";
}

template <typename T>
void __print(const stack<T> &s) {
    stack<T> copy = s; cerr << '[';
    bool first = true;
    while (!copy.empty()) { if (!first) cerr << ", "; first = false; __print(copy.top()); copy.pop(); }
    cerr << ']';
}

template <typename T>
void __print(const queue<T> &q) {
    queue<T> copy = q; cerr << '[';
    bool first = true;
    while (!copy.empty()) { if (!first) cerr << ", "; first = false; __print(copy.front()); copy.pop(); }
    cerr << ']';
}

template <typename T, typename C, typename Comp>
void __print(const priority_queue<T, C, Comp> &pq) {
    priority_queue<T, C, Comp> copy = pq; cerr << '[';
    bool first = true;
    while (!copy.empty()) { if (!first) cerr << ", "; first = false; __print(copy.top()); copy.pop(); }
    cerr << ']';
}

template <size_t N>
void __print(const bitset<N> &b) { cerr << b; }

template <typename T>
void __print(const optional<T> &opt) {
    if (opt) { cerr << "opt("; __print(*opt); cerr << ")"; } else cerr << "nullopt";
}

template <typename... Args>
void __print(const variant<Args...> &v) {
    visit([](const auto &arg) { __print(arg); }, v);
}

// 4. The Catch-all Container Printer (Bypasses SFINAE entirely)
template <typename T>
void __print(const T &x) {
    cerr << '{'; bool first = true;
    for (const auto &i : x) {
        if (!first) cerr << ", ";
        first = false;
        __print(i);
    }
    cerr << '}';
}

// 5. Variadic debug router
template <typename T, typename... Args>
void debug_out(const T &x, const Args &...args) {
    __print(x);
    if constexpr (sizeof...(args) > 0) {
        cerr << " | ";
        debug_out(args...);
    }
    else {
        cerr << '\n';
    }
}