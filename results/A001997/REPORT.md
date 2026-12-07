# A001997: new terms a(26)-a(29)

## Definition
A001997: number of different shapes formed by bending a wire of length n in the plane. Equivalently, it counts undirected trails (walks that do not reuse an edge, though they may cross themselves) of length n on the square lattice, up to translation, rotation and reflection. Offset 0. Directed trails are counted by A006817.

## Methods (written independently)
**Method A** (`method_a/`): Burnside's lemma over G = D4 x {id, reversal} (16 elements) acting on directed trails up to translation. For n >= 1, a(n) = (T(n) + F(n))/16, and a(0) = 1.
- T(n) = A006817(n) is computed by `trails2.c`, a single-threaded DFS with a 4-bit used-edge mask per vertex. The first step is fixed as E and the first turn as N, so T = 4(1+2L). The last three levels are counted inline.
- F(n) is the sum of fixed-point counts over the 15 non-identity elements, computed by `fixpts.c` with a constrained DFS. For s*reversal it enforces d_i = s(-d_{n-1-i}) and checks involution consistency.
- `brute.py` counts orbits by brute force for n <= 10.

**Method B** (`method_b/`): Burnside over the Klein four-group {id, swap L/R, reverse, reverse+swap} acting on turn words in {S,L,R}^(n-1). Rotations act trivially on turn words. a(n) = (W + 1 + Fix_rho + Fix_rhosigma)/4.
- W is computed by DFS on a 128x128 board with a per-vertex edge mask, using W = 1 + 2*#(first non-S letter is L). The last 3 steps are done in closed form, and totals are kept in __int128.
- Fix_rho counts palindromic words and Fix_rhosigma counts swap-palindromic words. Both are found by DFS over valid half words, which are then mirrored and checked again on a fresh board.
- `brute.py` enumerates all 4^n walks and canonicalises the point sequences under 8 symmetries x 2 directions x translation. It uses neither turn words nor Burnside. It agrees for n <= 10.

## Reproduce
Method A:

    cd method_a
    gcc -O3 -march=native -o trails2 trails2.c
    gcc -O3 -o fixpts fixpts.c
    nice -n 19 python3 brute.py 10
    for n in $(seq 0 29); do nice -n 19 ./trails2 $n; done > T.txt
    for n in $(seq 1 29); do nice -n 19 ./fixpts $n 2>/dev/null; done > F.txt
    python3 combine.py

Method B:

    cd method_b
    gcc -O3 -march=native -o turnwords turnwords.c
    nice -n 19 python3 brute.py 10
    for n in $(seq 0 28); do /usr/bin/time -f "time_n$n %e s" nice -n 19 ./turnwords $n; done > run_0_28.txt 2>&1
    /usr/bin/time -f "time_n29 %e s" nice -n 19 ./turnwords 29 > run_29.txt 2>&1
    cat run_0_28.txt run_29.txt > run_all.txt
    python3 check.py run_all.txt

## Runtimes (single core, nice 19, wall clock)
| n  | A: T(n) | B: full run |
|----|---------|-------------|
| 25 | 70 s    | 79 s        |
| 26 | 159 s   | 262 s       |
| 27 | 415 s   | 705 s       |
| 28 | 834 s   | 1223 s      |
| 29 | 2423 s  | 3189 s      |

The method A fixed-point counts for all n <= 29 took 11 s in total. n = 30 was not attempted. It would take about 110 min, which is over the 75-minute per-job limit.

## Agreement table
| n  | Method A a(n) | Method B a(n) | T(n) (A) = 4W(n) (B) | B: Fix_rho, Fix_rhosigma |
|----|---------------|---------------|----------------------|--------------------------|
| 26 | 47717866017   | 47717866017   | 763482430316         | 570077, 286411           |
| 27 | 131575844981  | 131575844981  | 2105208491748        | 411791, 845195           |
| 28 | 362705935287  | 362705935287  | 5803285527724        | 1563599, 795617          |
| 29 | 999162127918  | 999162127918  | 15986580203460       | 1117029, 2343777         |

The two methods agree on a(n) and also on the intermediate directed-trail count (T(n) = 4W(n)).

## Known-term check
Both methods reproduce every term in the OEIS data, a(0)..a(25), exactly (`combine.py` and `check.py`). Both brute-force checkers agree with the fast codes for n <= 10.

## Caveats
- The two methods were written separately, but both rest on Burnside's lemma and an edge-mask DFS. A shared conceptual error is therefore less likely than an independent one, but it is not ruled out. The brute-force checks do not use Burnside, but they only cover n <= 10.
- T(26..29) are also values of A006817. Whether A006817 already lists them was not checked.
- The new terms come from single runs on one machine, with no repeated runs.
