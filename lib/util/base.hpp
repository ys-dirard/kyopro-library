// @title 基本の型と chmin / chmax
// @tags 基本
// @usage chmin(best, x);  // best より x が小さければ best = x にして true を返す
// @usage chmax(best, x);  // best より x が大きければ best = x にして true を返す
// @complexity O(1)
// @verified abc361_c
// @author ai-assisted
#pragma once
#include <bits/stdc++.h>

using ll = long long;

// a より b が小さいとき a を b に書き換えて true を返す
template <class T, class U>
bool chmin(T& a, const U& b) {
    if (b < a) {
        a = b;
        return true;
    }
    return false;
}

// a より b が大きいとき a を b に書き換えて true を返す
template <class T, class U>
bool chmax(T& a, const U& b) {
    if (a < b) {
        a = b;
        return true;
    }
    return false;
}
