#!/usr/bin/env python3
"""Politely harvest OEIS entries for a set of queries into data/raw/<A-number>.json (1.5 s between requests)."""
import json, os, sys, time, urllib.parse, urllib.request
UA = "oeis-extend-research/0.1 (contact via github.com/Frostbyrne)"
os.makedirs("data/raw", exist_ok=True)
def fetch(q, start):
    url = "https://oeis.org/search?" + urllib.parse.urlencode({"q": q, "fmt": "json", "start": start})
    for attempt in range(4):
        try:
            with urllib.request.urlopen(urllib.request.Request(url, headers={"User-Agent": UA}), timeout=60) as r:
                return json.load(r)
        except Exception as e:
            time.sleep(10 * (attempt + 1))
    return None
for q in sys.argv[2:]:
    limit = int(sys.argv[1])
    for start in range(0, limit, 10):
        d = fetch(q, start)
        time.sleep(1.5)
        if not d: break
        for x in d:
            open(f"data/raw/A{x['number']:06d}.json", "w").write(json.dumps(x))
        print(q, start, len(d), flush=True)
        if len(d) < 10: break
