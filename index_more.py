#!/usr/bin/env python3
"""Index OEIS entries with keyword 'more' from oeisdata/seq into data/more.jsonl."""
import os, json, re, sys
root = "oeisdata/seq"
out = open("data/more.jsonl", "w")
n = 0
for d in sorted(os.listdir(root)):
    for f in sorted(os.listdir(f"{root}/{d}")):
        if not f.endswith(".seq"): continue
        lines = open(f"{root}/{d}/{f}", encoding="utf-8", errors="replace").read().splitlines()
        rec = {}
        for l in lines:
            if len(l) < 3 or l[0] != "%": continue
            tag = l[1]; body = l[3:].split(" ", 1)[1] if " " in l[3:] else ""
            rec.setdefault(tag, []).append(body)
        kw = ",".join(rec.get("K", [])).split(",")
        if "more" not in kw or "dead" in kw: continue
        data = "".join(rec.get("S", []) + rec.get("T", []) + rec.get("U", []))
        terms = [t for t in data.split(",") if t.strip()]
        links = rec.get("H", [])
        bfile = next((l for l in links if re.search(r"Table of n, a\(n\)", l)), "")
        m = re.search(r"n\s*=\s*(-?\d+)\.\.(\d+)", bfile)
        out.write(json.dumps({
            "id": f[:-4], "name": " ".join(rec.get("N", [])), "kw": kw, "terms": terms,
            "nterms": len(terms), "bfile_max_n": int(m.group(2)) if m else None,
            "offset": (rec.get("O", ["0"])[0].split(",")[0]),
            "refs": len(rec.get("D", [])), "links": len(links),
            "has_prog": bool(rec.get("o") or rec.get("p") or rec.get("t")),
            "prog": "\n".join(rec.get("o", []))[:1500], "math": "\n".join(rec.get("t", []))[:800],
            "ext": rec.get("E", [])[-3:], "comment": " ".join(rec.get("C", []))[:1200],
            "xref": " ".join(rec.get("Y", []))[:300], "author": " ".join(rec.get("A", []))[:200],
        }) + "\n")
        n += 1
print("indexed", n)
