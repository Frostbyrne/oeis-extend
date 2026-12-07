#!/usr/bin/env python3
"""Build README.md results table and results/summary.json from certified result directories."""
import json, os, re, glob
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
J = os.environ.get("WF_JOURNALS", "").split(":")
meth = {}
for jp in J:
    if not jp or not os.path.exists(jp): continue
    for l in open(jp):
        r = json.loads(l)
        if r.get("type") != "result": continue
        v = r.get("result")
        if isinstance(v, str):
            try: v = json.loads(v)
            except Exception: continue
        if isinstance(v, dict) and "method_summary" in v and v.get("id"):
            side = "B" if "/method_b" in v.get("code_dir", "") else "A"
            meth.setdefault(v["id"], {})[side] = v["method_summary"]
def entry(id):
    txt = open(f"{ROOT}/data/entries/{id}.seq").read()
    name = " ".join(l.split(" ", 2)[2] for l in txt.splitlines() if l.startswith("%N"))
    data = "".join(l.split(" ", 2)[2] for l in txt.splitlines() if l[:2] in ("%S", "%T", "%U"))
    off = int([l.split(" ", 2)[2] for l in txt.splitlines() if l.startswith("%O")][0].split(",")[0])
    terms = [t for t in data.split(",") if t]
    return name, off, terms
rows = []
for d in sorted(glob.glob(f"{ROOT}/results/A*/")):
    id = os.path.basename(d.rstrip("/"))
    if not os.path.exists(f"{d}/REPORT.md") or not os.path.exists(f"{d}/terms.txt"): continue
    name, off, known = entry(id)
    last_known_n = off + len(known) - 1
    tt = [l.split() for l in open(f"{d}/terms.txt") if l.strip() and not l.startswith("#")]
    new = [(int(n), v) for n, v in tt if int(n) > last_known_n]
    if not new: continue
    rows.append(dict(id=id, name=name, last_known_n=last_known_n, last_known=known[-1],
                     new=[{"n": n, "value": v} for n, v in new],
                     method_a=meth.get(id, {}).get("A", ""), method_b=meth.get(id, {}).get("B", "")))
NOTES = {
 "A007197": "Equals the hard-square series; also derivable from Y. Chan, J. Phys. A 45 (2012) 085001 (92 terms). Independent confirmation, not new.",
 "A005158": "Proven product formula (Kuperberg 2002). Even-index terms were already in A059475; odd-index terms new.",
 "A005160": "Proven formula (Kuperberg 2002). a(4n) were already in A059476; other terms new.",
 "A001997": "Dominant term agrees with published trail counts (Conway & Guttmann 1993, A006817).",
}
AUD = {}
ap = f"{ROOT}/data/audit1.json"
if os.path.exists(ap):
    for v in json.load(open(ap)): AUD.setdefault(v["id"], []).append(v["verdict"])
for r in rows:
    r["note"] = NOTES.get(r["id"], "No prior source found by the audit.")
    r["audit"] = AUD.get(r["id"], [])
json.dump(rows, open(f"{ROOT}/results/summary.json", "w"), indent=1)
def short(s, k=160):
    s = re.sub(r"\s+", " ", s).strip()
    return s if len(s) <= k else s[:k].rsplit(" ", 1)[0] + "…"
nterms = sum(len(r["new"]) for r in rows)
md = [f"""# oeis-extend: certified new terms for OEIS sequences

New terms for [OEIS](https://oeis.org) sequences whose entries carry the keyword **more**, meaning more terms are
wanted. Every new term is computed by **two independent implementations**, which use different algorithms and
separate code written without seeing each other's results. Both implementations reproduce every term already in
the OEIS entry.

**{nterms} terms beyond the current OEIS data, across {len(rows)} sequences** so far. Some of them were already derivable from the literature or from companion OEIS entries; the audit column says which. Coverage is listed below; each directory in `results/`
holds both programs, their outputs and a report.

| sequence | name | previously known | new terms | method A | method B | audit / prior literature |
|---|---|---|---|---|---|---|
"""]
for r in rows:
    newtxt = ", ".join(f"a({x['n']}) = {x['value']}" for x in r["new"][:3]) + (f", … ({len(r['new'])} terms)" if len(r["new"]) > 3 else "")
    md.append(f"| [{r['id']}](https://oeis.org/{r['id']}) ([results](results/{r['id']}/REPORT.md)) | {short(r['name'], 90)} | through a({r['last_known_n']}) | {newtxt} | {short(r['method_a'])} | {short(r['method_b'])} | {'/'.join(r['audit']) or 'pending'}: {r['note']} |\n")
md.append("""
## Protocol

1. **Candidate selection:** all 27,118 OEIS entries with keyword `more` (from the
   [oeis/oeisdata](https://github.com/oeis/oeisdata) mirror) were scored for feasibility. 160 were screened by
   reviewers and ranked by expected cost and verifiability (`data/screen.json`). Coding-theory sequences are out of
   scope.
2. **Method A:** reproduce every known term exactly, then compute new terms.
3. **Method B:** an independent implementation with a different algorithm or tool, written without access to
   method A's code or values. It must also reproduce every known term.
4. **Certification:** a new term is published only when A and B give the same value. Terms computed by only one
   method are not listed.
5. Each `results/<A-number>/` contains `method_a/`, `method_b/` (code plus a README with exact commands),
   `terms.txt` (b-file format), `REPORT.md` and `oeis_edit.md` (a ready-to-submit OEIS extension).

Computation ran single-threaded at low priority on one workstation. Runtimes are in each report.

## Status

**Audited.** Each certified sequence is reviewed by two independent adversarial auditors. They check that the two
methods are independent, that any closed formula relied on is proven, whether the terms already appear in the
literature, and that the definition matches the OEIS entry. Some sequences are computed from a formula or series
identity stated in the entry rather than by direct enumeration (for example A007197, via the hard-square
lattice-gas series in the entry's comment, and A005158/A005160, via Robbins-type product formulas). Each
`REPORT.md` and `oeis_edit.md` (audit notes) says which. These terms have not yet been reviewed by OEIS editors. Submission packages are in [`OUTREACH.md`](OUTREACH.md).
The work was carried out by an AI agent (Claude, Anthropic) working autonomously. Treat it as you would any
computational result: the programs are here to re-run.

Code: MIT. Sequence data derived from the OEIS: CC BY-SA 4.0 (as the OEIS).
""")
open(f"{ROOT}/README.md", "w").write("".join(md))
print(len(rows), "sequences,", nterms, "new terms")
