#!/usr/bin/env python3
"""정적 코드 규칙 검증: 줄 수, 80칸, if 중첩, expected JSON, CMake 일치."""
import json
import os
import re
import statistics
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CODE_EXT = (".h", ".hpp", ".cpp", ".qml")
SKIP_DIRS = {"third_party", "build", ".git"}


def walk_code_files():
    out = []
    for dp, dn, fn in os.walk(ROOT):
        dn[:] = [d for d in dn if d not in SKIP_DIRS]
        for f in sorted(fn):
            if f.endswith(CODE_EXT):
                out.append(os.path.join(dp, f))
    return sorted(out)


def strip_comments_and_strings(text):
    out = []
    i = 0
    n = len(text)
    while i < n:
        if text.startswith("//", i):
            j = text.find("\n", i)
            i = n if j < 0 else j
            continue
        if text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
            out.append(" ")
            continue
        c = text[i]
        if c == '"' or c == "'":
            q = c
            i += 1
            while i < n:
                if text[i] == "\\":
                    i += 2
                    continue
                if text[i] == q or text[i] == "\n":
                    i += 1
                    break
                i += 1
            out.append(" str ")
            continue
        out.append(c)
        i += 1
    return "".join(out)


def tokenize(text):
    return re.findall(r"[A-Za-z_$][A-Za-z0-9_$]*|[{}();]", text)


def nested_if_hits(text):
    toks = tokenize(strip_comments_and_strings(text))
    stack = []
    pending = None
    prev = ""
    hits = []
    for t in toks:
        if t == "if":
            if prev == "else":
                pending = None
            else:
                if pending == "if" or "if" in stack:
                    hits.append("if")
                pending = "if"
        elif t == "{":
            stack.append(pending if pending else "other")
            pending = None
        elif t == "}":
            if stack:
                stack.pop()
            pending = None
        elif t == ";":
            pending = None
        prev = t if t not in "{}();" else ""
    return hits


def cmake_refs():
    refs = {}
    for dp, dn, fn in os.walk(ROOT):
        dn[:] = [d for d in dn if d not in SKIP_DIRS]
        for f in fn:
            if f != "CMakeLists.txt":
                continue
            p = os.path.join(dp, f)
            text = open(p, encoding="utf-8").read()
            for m in re.finditer(r'"([^"]+\.(?:cpp|h|hpp|qml))"', text):
                full = os.path.normpath(os.path.join(dp, m.group(1)))
                refs.setdefault(full, []).append(p)
    return refs


def main():
    files = walk_code_files()
    counts = []
    over80 = []
    over90 = []
    buckets = {"<=60": 0, "61-70": 0, "71-80": 0, "81-90": 0, ">90": 0}
    if_hits = []
    for p in files:
        text = open(p, encoding="utf-8").read()
        lines = text.split("\n")
        if lines and lines[-1] == "":
            lines = lines[:-1]
        n = len(lines)
        counts.append(n)
        rel = os.path.relpath(p, ROOT)
        if n <= 60:
            buckets["<=60"] += 1
        elif n <= 70:
            buckets["61-70"] += 1
        elif n <= 80:
            buckets["71-80"] += 1
        elif n <= 90:
            buckets["81-90"] += 1
        else:
            buckets[">90"] += 1
            over90.append((rel, n))
        for idx, line in enumerate(lines, 1):
            if len(line) > 80:
                over80.append((rel, idx, len(line)))
        hits = nested_if_hits(text)
        if hits:
            if_hits.append((rel, len(hits)))

    print("== 코드 파일 줄 수 분포 (총 %d개: .h/.hpp/.cpp/.qml) ==" % len(files))
    for k, v in buckets.items():
        print("  %-6s : %d" % (k, v))
    print("  중앙값 %.1f, 최소 %d, 최대 %d, 합계 %d줄" % (
        statistics.median(counts), min(counts), max(counts), sum(counts)))
    print("  90줄 초과: %d건 %s" % (len(over90), over90[:10]))

    print("\n== 80칸 초과 줄 ==")
    print("  %d건 %s" % (len(over80), over80[:10]))

    print("\n== if 중첩 의심 ==")
    print("  %d건 %s" % (len(if_hits), if_hits[:10]))

    print("\n== expected JSON 유효성 ==")
    ex_dir = os.path.join(ROOT, "app/tests/expected")
    bad_json = []
    names = sorted(os.listdir(ex_dir)) if os.path.isdir(ex_dir) else []
    for name in names:
        if not name.endswith(".json"):
            continue
        try:
            json.load(open(os.path.join(ex_dir, name), encoding="utf-8"))
        except Exception as exc:  # noqa: BLE001
            bad_json.append((name, str(exc)))
    print("  %d개 중 유효 %d, 오류 %d %s" % (
        len(names), len(names) - len(bad_json), len(bad_json), bad_json[:5]))

    print("\n== CMakeLists 소스 등록 일치 ==")
    refs = cmake_refs()
    missing_on_disk = sorted(k for k in refs if not os.path.exists(k))
    code_files = [p for p in files if os.path.normpath(p) not in refs]
    print("  CMake 참조 %d개 중 디스크 누락: %d %s" % (
        len(refs), len(missing_on_disk),
        [os.path.relpath(x, ROOT) for x in missing_on_disk][:10]))
    print("  디스크 코드 파일 중 미등록: %d %s" % (
        len(code_files), [os.path.relpath(x, ROOT) for x in code_files][:10]))

    ok = (not over90 and not over80 and not if_hits and not bad_json
          and not missing_on_disk and not code_files)
    print("\n결과:", "PASS" if ok else "FAIL")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
