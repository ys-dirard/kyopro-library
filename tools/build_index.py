"""lib/ のヘッダーの先頭コメント（// @key 値）を読み、index.json と README.md の一覧を作る。
生成 AI は使わない、決まった処理だけのスクリプト。

使い方: python3 tools/build_index.py
"""
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
LIST_KEYS = {"tags": ",", "verified": None}  # None は空白区切り
MULTI_KEYS = {"usage"}  # 何行書いてもよい


def parse_header(text: str) -> dict:
    meta: dict = {"usage": []}
    for line in text.splitlines():
        m = re.match(r"\s*//\s*@(\w+)\s?(.*)$", line)
        if not m:
            if line.strip() and not line.strip().startswith("//"):
                break  # コードが始まったら終わり
            continue
        key, val = m.group(1), m.group(2).strip()
        if key in MULTI_KEYS:
            if val:
                meta[key].append(val)
        elif key in LIST_KEYS:
            sep = LIST_KEYS[key]
            meta[key] = [v.strip() for v in (val.split(sep) if sep else val.split()) if v.strip()]
        else:
            meta[key] = val
    return meta


def collect() -> list:
    items = []
    for p in sorted((ROOT / "lib").rglob("*.hpp")):
        text = p.read_text(encoding="utf-8")
        meta = parse_header(text)
        rel = p.relative_to(ROOT / "lib").as_posix()
        deps = re.findall(r'^\s*#include\s+"([^"]+)"', text, re.M)
        items.append({
            "path": rel,
            "title": meta.get("title", rel),
            "tags": meta.get("tags", []),
            "usage": meta.get("usage", []),
            "complexity": meta.get("complexity", ""),
            "verified": meta.get("verified", []),
            "author": meta.get("author", ""),
            "deps": deps,
            "code": text,
        })
    return items


def write_readme(items: list) -> None:
    readme = ROOT / "README.md"
    text = readme.read_text(encoding="utf-8")
    rows = ["| ファイル | 内容 | 計算量 | 確かめた問題 | 書いた人 |", "|---|---|---|---|---|"]
    for it in items:
        ver = " ".join(it["verified"]) or "—"
        who = {"self": "自分", "ai-assisted": "AI と一緒"}.get(it["author"], it["author"] or "—")
        rows.append(f"| [`{it['path']}`](lib/{it['path']}) | {it['title']} | {it['complexity'] or '—'} | {ver} | {who} |")
    block = "<!-- index:start -->\n" + "\n".join(rows) + "\n<!-- index:end -->"
    text = re.sub(r"<!-- index:start -->.*?<!-- index:end -->", lambda m: block, text, flags=re.S)
    readme.write_text(text, encoding="utf-8")


def main() -> None:
    items = collect()
    (ROOT / "index.json").write_text(json.dumps(items, ensure_ascii=False, indent=1), encoding="utf-8")
    write_readme(items)
    print(f"{len(items)} 件を index.json と README.md に書いた")


if __name__ == "__main__":
    main()
