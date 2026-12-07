# A005160 — method B: direct transfer-matrix count (no product formula)

Counts quarter-turn-invariant n x n alternating sign matrices directly, without the
Robbins/Kuperberg/Razumov-Stroganov product formulas.

Model: an n x n ASM is equivalent to a height function h on the (n+1)x(n+1) grid points with
boundary h(i,0)=i, h(0,j)=j, h(n,j)=n-j, h(i,n)=n-i and |h(p)-h(q)|=1 for grid neighbours
(h = i+j-2*cornersum). Quarter-turn invariance of the ASM is h(j,n-i) = n - h(i,j).
The grid is split into concentric square rings; by symmetry each ring is fixed by one quarter
(side) of length s=n-2k. A transfer matrix maps ring k to ring k+1, cell by cell (frontier DP),
enforcing all neighbour constraints, the twisted closure where a quarter meets its rotated copy,
and (n even) the centre value n/2. Counts are exact (Python ints; multi-limb 64-bit integers
with overflow abort in C++).

Files
- `ring.py` — simple version (enumerates whole next-ring quarters by DFS). Verified n=1..26.
- `frontier.py` — cell-by-cell Python version. Verified n=1..33.
- `qtasm.cpp` — C++ version of frontier.py with compact 128-bit state keys, sort+merge aggregation.
- `terms.txt` — final "n a(n)" lines (from qtasm, n=1..last completed).
- `c_terms.txt`, `c_log.txt`, `py_terms.txt`, `py_log.txt` — raw run outputs / timings / peak state counts.

Commands
```
nice -n 19 python3 ring.py 1 26            # matches OEIS data n=1..16
nice -n 19 python3 frontier.py 1 33         # identical to ring.py for 1..26
nice -n 19 g++ -O2 -march=native -o qtasm qtasm.cpp
nice -n 19 ./qtasm 1 33 > c_terms.txt 2> c_log.txt   # identical to Python for 1..33
(ulimit -v 12000000; for n in $(seq 34 60); do timeout 4500 nice -n 19 ./qtasm $n $n >> c_terms.txt 2>> c_log.txt || break; done)
```
All runs single-threaded. Cost grows about 1.45x in peak states per unit n (and ~2.5x time per 2 n).

Results / stopping point
- Reproduces all 16 OEIS terms (n=1..16); ring.py, frontier.py and qtasm agree on every overlap (1..26, 1..33).
- terms.txt holds n=1..49. Times per term: n=45 299 s, 47 340 s, 48 780 s, 49 1425 s (peak 37.5M states, about 6 GB RAM).
- n=50 aborted with std::bad_alloc under the 12 GB `ulimit -v` cap. n=51 would need about 80M states, more than 11 GB,
  and about 60 min, so the run stopped there. (a(50)=0 by the centre-parity argument: the centre needs h=n/2=25, but
  h(25,25) must be even. That value was not computed by the DP, so it is not reported.)
- The limb-width heuristic in qtasm.cpp was tightened (0.12n^2+64 -> 0.1n^2+32 bits) after n=44.
  Overflow is detected and aborts, so this only affects memory use. Terms n<=44 come from the
  earlier build. The current build reproduces n=1..33 identically.
