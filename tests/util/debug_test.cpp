// debug は LOCAL があれば標準エラーに出し、なければ何もしない。両方でコンパイルが通ることを確かめる
#include "util/debug.hpp"

#include <bits/stdc++.h>
using namespace std;

int main() {
    int x = 3;
    vector<pair<int, string>> v = {{1, "a"}, {2, "b"}};
    map<int, int> m = {{1, 2}};
    debug(x, v, m, make_pair(1, 2));
    if (x != 3) return 1;
    cout << "debug: ok" << endl;
    return 0;
}
