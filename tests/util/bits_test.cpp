// bits のテスト：決まった例と、素朴な方法（全部の数を調べる）との比較
#include "util/bits.hpp"

#include <bits/stdc++.h>
using namespace std;

int main() {
    // has_bit・bit_count・bits_of の決まった例
    assert(has_bit(13, 0) && !has_bit(13, 1) && has_bit(13, 2) && has_bit(13, 3));   // 13 = 1101
    assert(bit_count(13) == 3 && bit_count(0) == 0);
    assert((bits_of(13) == vector<int>{0, 2, 3}));
    assert(bits_of(0).empty());
    assert(has_bit(1LL << 40, 40) && !has_bit(1LL << 40, 39));                       // 32 けたを超える mask
    assert(bit_count((1LL << 62) - 1) == 62);

    // 素朴な方法と比べる
    mt19937_64 rng(2026);
    for (int t = 0; t < 2000; t++) {
        long long m = (long long)(rng() >> 1);
        if (t % 2) m &= (1LL << (rng() % 20)) - 1;   // 小さい数も試す
        int cnt = 0;
        vector<int> idx;
        for (int i = 0; i < 63; i++) {
            bool b = (m / (1LL << i)) % 2 == 1;
            assert(has_bit(m, i) == b);
            if (b) { cnt++; idx.push_back(i); }
        }
        assert(bit_count(m) == cnt);
        assert(bits_of(m) == idx);
    }

    // for_each_submask：mask の部分集合をちょうど 1 回ずつ、大きい順に
    assert(([] { vector<long long> v; for_each_submask(0b101, [&](long long s) { v.push_back(s); }); return v; }()
            == vector<long long>{0b101, 0b100, 0b001, 0b000}));
    for (int n = 0; n <= 10; n++) {
        for (int mask = 0; mask < (1 << n); mask++) {
            vector<long long> got;
            for_each_submask(mask, [&](long long s) { got.push_back(s); });
            vector<long long> expect;
            for (int s = (1 << n) - 1; s >= 0; s--) {
                if ((s & ~mask) == 0) expect.push_back(s);   // s のどの 1 も mask の中
            }
            assert(got == expect);
            assert((long long)got.size() == (1LL << bit_count(mask)));
        }
    }

    // for_each_combination：1 がちょうど k 個の数を、小さい順に 1 回ずつ
    assert(([] { vector<long long> v; for_each_combination(4, 2, [&](long long s) { v.push_back(s); }); return v; }()
            == vector<long long>{0b0011, 0b0101, 0b0110, 0b1001, 0b1010, 0b1100}));
    for (int n = 0; n <= 14; n++) {
        for (int k = -1; k <= n + 1; k++) {
            vector<long long> got;
            for_each_combination(n, k, [&](long long s) { got.push_back(s); });
            vector<long long> expect;
            for (long long s = 0; s < (1LL << n); s++) {
                if (bit_count(s) == k) expect.push_back(s);
            }
            assert(got == expect);
        }
    }
    // 大きい n でも数が合う：C(62, 2) = 1891、最後は上の 2 けた
    long long c = 0, last = -1;
    for_each_combination(62, 2, [&](long long s) { c++; last = s; });
    assert(c == 1891 && last == ((1LL << 61) | (1LL << 60)));

    cout << "bits: ok" << endl;
    return 0;
}
