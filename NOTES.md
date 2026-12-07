# oeis-extend — certified new terms for OEIS "more" sequences

Started 2026-12-07 (assigned by the Paseo monitor as the next /goal project after ~/decoder-conformance).
Off-limits (sibling-owned): coding theory / covering codes (bt-math), Erdős Lean, matrix-exp, etc.

## Data
- OEIS search API rate-limits (HTTP 403 after ~110 requests). Use the GitHub mirror instead:
  `oeisdata/` = shallow clone of github.com/oeis/oeisdata; seq/ working tree DELETED to save disk; read entries with
  `git -C oeisdata show HEAD:seq/A123/A123456.seq`. (git-lfs is not installed: checkout needed filter.lfs.* disabled.)
- `index_more.py` → data/more.jsonl (27,118 keyword:more entries); `score.py` → data/candidates.json (3,689).
- Screen workflow (16 agents) → data/screen.json (160 assessed, 92 feasible); wave 1 = 41 priority-1 → data/wave1.json.
- Skipped: the 283-sequence "Rule N" 2-D cellular automaton family (already extended to n=15 by Blomberg; next term ~1e15 updates).

## Certification protocol
Method A (reproduce ALL known terms, compute new) → Method B (independent algorithm, blind to A's values) →
certified only when A and B agree on a value and both reproduce all known terms. Output: results/<ID>/{method_a,method_b,terms.txt,REPORT.md,oeis_edit.md}.
Constraints: nice 19, ≤2 local cores (workflow runs targets 2 at a time), ≤2 Actions jobs, disk ~3 GB free.
