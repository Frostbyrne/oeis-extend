#!/usr/bin/env python3
"""Copy the publishable tree to ../oeis-extend-public: skips binaries (ELF), large files, the oeisdata mirror and bulk data."""
import os, shutil, sys
SRC = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DST = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(SRC), "oeis-extend-public")
SKIP_DIRS = {"oeisdata", "raw", ".git", "__pycache__", "target", "build", "node_modules"}
SKIP_FILES = {"more.jsonl", "harvest.log", "probe.json"}
os.makedirs(DST, exist_ok=True)
n = 0
for dp, dns, fns in os.walk(SRC):
    dns[:] = [d for d in dns if d not in SKIP_DIRS]
    if os.path.basename(dp) == "results":
        dns[:] = [d for d in dns if os.path.exists(os.path.join(dp, d, "REPORT.md"))]
    for f in fns:
        p = os.path.join(dp, f)
        if f in SKIP_FILES or os.path.getsize(p) > 2_000_000: continue
        with open(p, "rb") as fh:
            if fh.read(4) == b"\x7fELF": continue
        rel = os.path.relpath(p, SRC)
        q = os.path.join(DST, rel)
        os.makedirs(os.path.dirname(q), exist_ok=True)
        data = open(p, "rb").read()
        try:
            t = data.decode()
            t = t.replace(SRC + "/", "").replace(SRC, ".").replace("~/", "~/")
            data = t.encode()
        except UnicodeDecodeError:
            pass
        open(q, "wb").write(data); n += 1
print("exported", n, "files to", DST)
