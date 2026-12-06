// GCC の <bits/stdc++.h> の代わり（clang / libc++ 用）。
// Mac の clang には bits/stdc++.h がないので、kp と tests/run_tests.sh は clang を使うときだけ
// このフォルダを -I に足す。GCC（AtCoder のジャッジを含む）では使われない。
// 入っていないヘッダーがあってもコンパイルが止まらないよう、__has_include で確かめてから読む。
#pragma once

#define KP_TRY_INCLUDE(h) __has_include(h)

// C のヘッダー
#include <cassert>
#include <cctype>
#include <cerrno>
#include <cfloat>
#include <climits>
#include <clocale>
#include <cmath>
#include <csetjmp>
#include <csignal>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cwchar>
#include <cwctype>
#if __has_include(<cinttypes>)
#include <cinttypes>
#endif
#if __has_include(<cfenv>)
#include <cfenv>
#endif

// C++ のヘッダー
#include <algorithm>
#include <array>
#include <atomic>
#include <bitset>
#include <chrono>
#include <complex>
#include <deque>
#include <exception>
#include <forward_list>
#include <fstream>
#include <functional>
#include <initializer_list>
#include <iomanip>
#include <ios>
#include <iosfwd>
#include <iostream>
#include <istream>
#include <iterator>
#include <limits>
#include <list>
#include <locale>
#include <map>
#include <memory>
#include <new>
#include <numeric>
#include <ostream>
#include <queue>
#include <random>
#include <ratio>
#include <regex>
#include <set>
#include <sstream>
#include <stack>
#include <stdexcept>
#include <streambuf>
#include <string>
#include <system_error>
#include <tuple>
#include <type_traits>
#include <typeindex>
#include <typeinfo>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <valarray>
#include <vector>
#if __has_include(<thread>)
#include <condition_variable>
#include <future>
#include <mutex>
#include <thread>
#endif

// C++17 以降（コンパイラが対応していれば読む）
#if __cplusplus >= 201703L
#if __has_include(<any>)
#include <any>
#endif
#if __has_include(<optional>)
#include <optional>
#endif
#if __has_include(<variant>)
#include <variant>
#endif
#if __has_include(<string_view>)
#include <string_view>
#endif
#if __has_include(<charconv>)
#include <charconv>
#endif
#endif

// C++20 以降
#if __cplusplus > 201703L
#if __has_include(<bit>)
#include <bit>
#endif
#if __has_include(<compare>)
#include <compare>
#endif
#if __has_include(<concepts>)
#include <concepts>
#endif
#if __has_include(<numbers>)
#include <numbers>
#endif
#if __has_include(<span>)
#include <span>
#endif
#if __has_include(<ranges>)
#include <ranges>
#endif
#endif
