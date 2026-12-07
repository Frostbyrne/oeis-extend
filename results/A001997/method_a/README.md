# A001997, method A: direct trail enumeration plus Burnside

a(n) is the number of undirected trails (edge-self-avoiding walks) of length n on Z^2, counted up to
translation, rotation, reflection, and reversal. G = D4 x {id, reversal} has 16 elements. By Burnside,
for n >= 1:

    a(n) = (T(n) + F(n)) / 16

- T(n) is the number of directed trails from the origin (= A006817), computed by `trails2.c`.
  It is a DFS with per-vertex used-edge masks. It fixes the first step as E and the first turn as N,
  so T = 4*(1 + 2L). The last three levels are counted inline.
- F(n) is the sum of fixed-point counts over the 15 non-identity group elements, computed by `fixpts.c`.
  It uses a constrained DFS: for a reversal element g = s*rev, the steps must satisfy
  d_i = s(-d_{n-1-i}) and the involution check d_{n-1-i} = s(-d_i).
- `brute.py` counts orbits directly by canonical forms for n <= 10. This is an independent check of
  the Burnside code.
- `combine.py` checks the results against the OEIS data a(0..25) and writes `terms.txt`.

The program is independent of the literature: no A006817 values were imported.

## Commands (single core, nice 19)

    gcc -O3 -march=native -o trails2 trails2.c
    gcc -O3 -o fixpts fixpts.c
    nice -n 19 python3 brute.py 10
    for n in $(seq 0 29); do nice -n 19 ./trails2 $n; done > T.txt
    for n in $(seq 1 29); do nice -n 19 ./fixpts $n 2>/dev/null; done > F.txt
    python3 combine.py

`trails.c` is an earlier, slower byte-array version. It gives the same T(n) values.

Timings (wall clock): T(25) 70 s, T(26) 159 s, T(27) 415 s, T(28) 834 s. T(29) took 2423 s; see timing.log.
T(30) would take about 2.7 times as long as T(29), which is more than the 75-minute limit, so the run stops at n=29.
