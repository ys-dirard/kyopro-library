#include "util/base.hpp"

#include <bits/stdc++.h>
using namespace std;

int main() {
    ll best = 10;
    assert(chmin(best, 3) && best == 3);
    assert(!chmin(best, 5) && best == 3);
    assert(chmax(best, 7LL) && best == 7);
    assert(!chmax(best, 7) && best == 7);
    cout << "base: ok" << endl;
    return 0;
}
