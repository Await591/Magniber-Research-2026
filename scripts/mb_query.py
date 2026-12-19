"""MalwareBazaar 查询/下载助手。Auth-Key 只从环境变量 MB_API_KEY 读取，绝不写入任何文件。

用途：把样本拉到本地供 IDA/REA 做静态分析。本脚本从不执行样本，也不解压（压缩包用 7-Zip 单独处理）。
下载后的 .zip 与解压出的载荷应放在 data/malware，并保持 .bin 扩展名；这些文件已在 .gitignore 中排除，
不要提交到仓库。

    python -B -X utf8 scripts/mb_query.py tag Magniber [--since 2022-04-01 --until 2022-07-01] [--type exe]
    python -B -X utf8 scripts/mb_query.py sig Magniber
    python -B -X utf8 scripts/mb_query.py info <sha256>
    python -B -X utf8 scripts/mb_query.py get <sha256> <dest_dir>
"""

from __future__ import annotations

import argparse
import hashlib
import json
import os
import sys
import urllib.error
import urllib.parse
import urllib.request
from pathlib import Path

API = "https://mb-api.abuse.ch/api/v1/"


def post(data: dict, raw: bool = False):
    key = os.environ.get("MB_API_KEY")
    if not key:
        sys.exit("请先设置环境变量 MB_API_KEY（脚本不会把密钥写入文件）")
    req = urllib.request.Request(API, data=urllib.parse.urlencode(data).encode(),
                                 headers={"Auth-Key": key, "User-Agent": "Mozilla/5.0"})
    try:
        with urllib.request.urlopen(req, timeout=120) as r:
            body = r.read()
            ctype = r.headers.get_content_type()
    except urllib.error.HTTPError as exc:
        sys.exit(f"HTTP {exc.code}: {exc.read()[:300]!r}")
    except (urllib.error.URLError, TimeoutError, OSError) as exc:
        sys.exit(f"网络请求失败：{exc}")
    if raw:
        return body
    if ctype != "application/json":
        sys.exit(f"意外响应 {ctype}: {body[:200]!r}")
    return json.loads(body)


def brief(entry: dict) -> dict:
    return {
        "first_seen": entry.get("first_seen"),
        "sha256": entry.get("sha256_hash"),
        "type": entry.get("file_type"),
        "size": entry.get("file_size"),
        "name": entry.get("file_name"),
        "signature": entry.get("signature"),
        "tags": entry.get("tags"),
        "vendor_intel": list((entry.get("vendor_intel") or {}).keys()) if isinstance(entry.get("vendor_intel"), dict) else None,
    }


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("tag")
    p.add_argument("tag")
    p.add_argument("--since")
    p.add_argument("--until")
    p.add_argument("--type")
    p = sub.add_parser("sig")
    p.add_argument("signature")
    p.add_argument("--since")
    p.add_argument("--until")
    p.add_argument("--type")
    p = sub.add_parser("info")
    p.add_argument("sha256")
    p = sub.add_parser("get")
    p.add_argument("sha256")
    p.add_argument("dest_dir", type=Path)
    args = parser.parse_args()

    if args.cmd in ("tag", "sig"):
        query = "get_taginfo" if args.cmd == "tag" else "get_siginfo"
        field = "tag" if args.cmd == "tag" else "signature"
        resp = post({"query": query, field: getattr(args, field), "limit": 1000})
        if resp.get("query_status") != "ok":
            sys.exit(f"查询失败: {resp}")
        rows = [brief(e) for e in resp.get("data", [])]
        if args.since:
            rows = [r for r in rows if r["first_seen"] >= args.since]
        if args.until:
            rows = [r for r in rows if r["first_seen"] <= args.until]
        if args.type:
            rows = [r for r in rows if r["type"] == args.type]
        rows.sort(key=lambda r: r["first_seen"] or "")
        print(json.dumps({"total": len(resp.get("data", [])), "matching": len(rows), "rows": rows}, ensure_ascii=False, indent=1))

    elif args.cmd == "info":
        resp = post({"query": "get_info", "hash": args.sha256})
        print(json.dumps(resp, ensure_ascii=False, indent=1))

    elif args.cmd == "get":
        body = post({"query": "get_file", "sha256_hash": args.sha256}, raw=True)
        if body[:1] == b"{":
            sys.exit(f"下载失败: {body[:300]!r}")
        args.dest_dir.mkdir(parents=True, exist_ok=True)
        target = args.dest_dir / (args.sha256 + ".zip")
        target.write_bytes(body)
        print(json.dumps({"saved": str(target), "zip_bytes": len(body), "zip_sha256": hashlib.sha256(body).hexdigest()}))


if __name__ == "__main__":
    main()
