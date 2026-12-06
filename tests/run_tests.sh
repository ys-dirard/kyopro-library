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
[ -n "$CXX" ] || { echo "GCC が見つかりません（Mac は brew install gcc）"; exit 1; }
status=0
for t in $(find tests -name '*_test.cpp' | sort); do
    out=".build/$(echo "$t" | tr '/' '_' | sed 's/\.cpp$//')"
    for flag in "" "-DLOCAL"; do
        if ! "$CXX" -std=gnu++23 -O2 -Wall -Wextra $flag -I lib -o "$out" "$t"; then
            echo "コンパイル失敗: $t $flag"; status=1; continue
        fi
        if ! "$out" 2>/dev/null; then
            echo "失敗: $t $flag"; status=1
        fi
    done
done
exit $status
