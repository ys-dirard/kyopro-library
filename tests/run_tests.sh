#!/usr/bin/env bash
# lib/ のテストを全部コンパイルして実行する。1 つでも失敗したら止まる。
set -euo pipefail
cd "$(dirname "$0")/.."
mkdir -p .build
# GCC を探す（Mac の g++ は clang なので、Homebrew の g++-15 などを優先する）
CXX="${CXX:-}"
if [ -z "$CXX" ]; then
    for c in $(compgen -c g++- | grep -E '^g\+\+-[0-9]+$' | sort -t- -k2 -nr | uniq) g++; do
        if command -v "$c" >/dev/null && "$c" --version 2>/dev/null | grep -q "Free Software Foundation"; then CXX="$c"; break; fi
    done
fi
STD="-std=gnu++23"
EXTRA=""
if [ -z "$CXX" ]; then
    # GCC がなければ clang を使う（bits/stdc++.h は compat/ で補い、通る中で一番新しい言語の版を選ぶ）
    for c in clang++ c++ g++; do
        if command -v "$c" >/dev/null && "$c" --version 2>/dev/null | grep -qi clang; then CXX="$c"; break; fi
    done
    [ -n "$CXX" ] || { echo "C++ のコンパイラが見つかりません（Mac は xcode-select --install）"; exit 1; }
    EXTRA="-I compat"
    STD="-std=c++17"
    for s in gnu++20 gnu++2a gnu++17; do
        if echo 'int main(){}' | "$CXX" -std=$s -fsyntax-only -x c++ - 2>/dev/null; then STD="-std=$s"; break; fi
    done
    echo "GCC がないので $CXX $STD でテストします"
fi
status=0
for t in $(find tests -name '*_test.cpp' | sort); do
    out=".build/$(echo "$t" | tr '/' '_' | sed 's/\.cpp$//')"
    for flag in "" "-DLOCAL"; do
        if ! "$CXX" $STD -O2 -Wall -Wextra $flag $EXTRA -I lib -o "$out" "$t"; then
            echo "コンパイル失敗: $t $flag"; status=1; continue
        fi
        if ! "$out" 2>/dev/null; then
            echo "失敗: $t $flag"; status=1
        fi
    done
done
exit $status
