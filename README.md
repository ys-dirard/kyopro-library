# kyopro-library

AtCoder（C++）用の自作ライブラリです。日々の練習で必要になった処理を、テストを付けて少しずつ足しています。

提出するときは、解答集リポジトリ [atcoder-solutions](https://github.com/ys-dirard/atcoder-solutions) の `kp copy` で `#include "..."` を展開し、このリポジトリの URL を先頭に付けた 1 つのファイルにしてから提出します。

## 生成 AI のルールとの関係

このライブラリには、生成 AI と一緒に書いたコード（各ファイルの `@author ai-assisted`）が含まれます。AtCoder の生成 AI 対策ルール（20261014 版）では、コンテスト開始前に作ったこうしたコードは、開始前に Web で公開されていて、提出するソースに出典の URL が書かれていれば使えます。

- このリポジトリは公開しておく。コンテストで使う変更は、開始前に push しておく
- 提出するコードには、`kp copy` が自動でこのリポジトリの URL とコミットを書き込む
- コンテスト中は、生成 AI（チャット、Copilot などの補完）を使わない

## 一覧

`python3 tools/build_index.py` で、各ファイルの先頭コメントから作り直します。

<!-- index:start -->
| ファイル | 内容 | 計算量 | 確かめた問題 | 書いた人 |
|---|---|---|---|---|
| [`util/argsort.hpp`](lib/util/argsort.hpp) | argsort：値の順に並べた添字 | O(N log N) | abc323_b abc448_c | AI と一緒 |
| [`util/base.hpp`](lib/util/base.hpp) | 基本の型と chmin / chmax | O(1) | abc361_c | AI と一緒 |
| [`util/bits.hpp`](lib/util/bits.hpp) | bits：ビット演算の小道具（けた・1 の個数・部分集合・K 個の組み合わせ） | has_bit・bit_count O(1)、bits_of O(けた数)、for_each_submask O(2^(mask の 1 の個数))、for_each_combination O(C(N, K)) | abc479_c abc321_c typical90_b | AI と一緒 |
| [`util/debug.hpp`](lib/util/debug.hpp) | debug：手元でだけ値を表示する | 表示する要素数に比例 | — | AI と一緒 |
<!-- index:end -->

## ファイルの書き方

各ヘッダーの先頭に、次の形のコメントを書きます。`@usage` は何行書いても構いません。

```cpp
// @title argsort：値の順に並べた添字
// @tags ソート
// @usage vector<int> idx = argsort(A);
// @complexity O(N log N)
// @verified abc323_b abc448_c
// @author ai-assisted   （自分で書いたものは self）
#pragma once
```

- `@verified` には、そのコードを使って AC した問題の ID を書きます
- テストは `tests/` に `*_test.cpp` として置き、`tests/run_tests.sh` で全部実行します（手元用の `-DLOCAL` 付きと、提出時と同じ付けない場合の両方）
- `compat/bits/stdc++.h` は、GCC がない環境（Mac の clang など）で `#include <bits/stdc++.h>` を使えるようにするための代わりのファイルです。kp と `tests/run_tests.sh` が clang を使うときだけ読みます。提出するコードには入りません

## ライセンス

MIT
