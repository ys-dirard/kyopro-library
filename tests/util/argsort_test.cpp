// argsort のテスト：決まった例と、ランダムな配列で素朴な方法と比べる
#include "util/argsort.hpp"

#include <bits/stdc++.h>
using namespace std;

int main() {
    // 決まった例
    vector<int> a = {30, 10, 20, 10};
    assert((argsort(a) == vector<int>{1, 3, 2, 0}));              // 同じ値は添字の小さい順
    assert((argsort(a, greater<>()) == vector<int>{0, 2, 1, 3}));
    vector<int> win = {3, 1, 4, 5, 3, 0, 5};                       // ABC323 B 入力例 2
    auto order = argsort(7, [&](int i, int j) { return win[i] > win[j]; });
    assert((order == vector<int>{3, 6, 2, 0, 4, 1, 5}));

    // ランダム：(値, 添字) の組を並べた結果と一致するか
    mt19937 rng(12345);
    for (int t = 0; t < 1000; t++) {
        int n = rng() % 20;
        vector<int> v(n);
        for (auto& x : v) x = rng() % 5;
        vector<pair<int, int>> p(n);
        for (int i = 0; i < n; i++) p[i] = {v[i], i};
        sort(p.begin(), p.end());
        auto idx = argsort(v);
        for (int i = 0; i < n; i++) assert(idx[i] == p[i].second);
    }
    cout << "argsort: ok" << endl;
    return 0;
}
