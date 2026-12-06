// @title argsort：値の順に並べた添字
// @tags ソート
// @usage vector<int> idx = argsort(A);                 // A[idx[0]] <= A[idx[1]] <= ...（同じ値は添字の小さい順）
// @usage vector<int> idx = argsort(A, greater<>());    // 大きい順
// @usage vector<int> idx = argsort(N, [&](int i, int j) { return win[i] > win[j]; });  // 添字 0..N-1 を好きな基準で
// @complexity O(N log N)
// @verified abc323_b abc448_c
// @author ai-assisted
#pragma once
#include <bits/stdc++.h>

// 添字 0, 1, ..., n-1 を、cmp(i, j) が true なら i を前に置く順に並べる。
// 同じ順位どうしは添字の小さい順（stable_sort を使う）。
template <class Compare>
std::vector<int> argsort(int n, Compare cmp) {
    std::vector<int> idx(n);
    std::iota(idx.begin(), idx.end(), 0);
    std::stable_sort(idx.begin(), idx.end(), cmp);
    return idx;
}

// 配列 a の値の順に並べた添字。比較は値どうしの less（既定）か、渡した比較関数。
template <class T, class Less = std::less<>>
std::vector<int> argsort(const std::vector<T>& a, Less less = Less()) {
    return argsort((int)a.size(), [&](int i, int j) { return less(a[i], a[j]); });
}
