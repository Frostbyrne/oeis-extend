#!/usr/bin/env python3
import json, re
EXCL = re.compile(r"\bprime\b.*such that|such that .*\bprime|is prime|are prime|primes p |probable prime|\bcode|covering|hamming|error.correct|ramsey|decimal expansion|continued fraction|record|collatz|busy beaver|\bknot|polyomino|lattice animal|self-avoiding|go\b|chess|queens|hard to|unknown|conjectur", re.I)
def year(e):
    ys = [int(y) for y in re.findall(r"\b(19\d\d|20\d\d)\b", " ".join(e))]
    return max(ys) if ys else 0
rows = []
for l in open("data/more.jsonl"):
    r = json.loads(l)
    nm = r["name"]
    if EXCL.search(nm) or "hard" in r["kw"] or "cons" in r["kw"] or "fini" in r["kw"] or "full" in r["kw"]: continue
    if not nm.lower().startswith("number of"): continue
    t = r["terms"]
    if not (6 <= len(t) <= 40): continue
    if r["bfile_max_n"] is not None and r["bfile_max_n"] - int(r["offset"] or 0) + 1 > len(t) + 2: continue
    try: last = abs(int(t[-1]))
    except: continue
    if last > 10**40: continue
    y = year(r["ext"] + [r["author"]])
    if y >= 2024: continue
    s = 0
    s += min(r["refs"], 5) * 2          # cited in literature
    s += 3 if r["has_prog"] else 0      # brute force exists
    s += 2 if "nice" in r["kw"] else 0
    s += 2 if y and y < 2015 else 0     # stale
    s -= 2 if len(t) > 30 else 0
    rows.append((s, r["id"], len(t), r["refs"], y, nm[:110]))
rows.sort(reverse=True)
json.dump([dict(score=s, id=i, nterms=n, refs=rf, lastyear=y, name=nm) for s,i,n,rf,y,nm in rows], open("data/candidates.json","w"), indent=0)
print(len(rows))
for x in rows[:40]: print(x)
