# A005158: new terms a(13)-a(24)

## Definition
A005158: number of n X n alternating sign matrices (ASMs) that are invariant under a half-turn (180-degree rotation), offset 1. The OEIS data has a(1)..a(12) = 1, 2, 3, 10, 25, 140, 588, 5544, 39204, 622908, 7422987, 198846076.

## Methods (independent implementations)
**Method A** (`method_a/htsasm.c`, `method_a/run.py`): a single-threaded C transfer matrix that works cell by cell over the top floor(n/2) rows. The state is the column partial sums in {0,1}^n plus a row partial-sum bit. Each cell either keeps the state or swaps (0,0) and (1,1). Closure for even n: c_j + c_{n+1-j} = 1 for all j. For odd n, the forced middle row r_j = 1 - c_j - c_{n+1-j} must alternate +1,-1,...,+1. Counts are kept mod 2^128 and mod 2^61-1 and combined by CRT. The modulus is about 2^189, which is larger than every value computed.

**Method B** (`method_b/htasm_rows.c`): a single-threaded C DP that goes one whole row at a time through the monotone triangle. The state is the k-subset S_k (bitmask). All interlacing successors are enumerated by recursion. After m = floor(n/2) rows, let T = complement(reverse(S_m)). Even n requires T == S_m. For odd n, T must interlace S_m. The arithmetic is exact 192-bit integers that abort on overflow, with no modular arithmetic. It was validated against a Python brute force (`method_b/brute.py`), which enumerates all ASMs and checks A == rot180(A) for n <= 7.

## Reproduce
    cd method_a && gcc -O2 -march=native -o htsasm htsasm.c && python3 run.py 27
    cd method_b && gcc -O2 -o htasm_rows htasm_rows.c
    for n in $(seq 1 24); do nice -n 19 ./htasm_rows $n; done
    nice -n 19 python3 brute.py 7
    python3 formula.py 27

## Runtimes (one core, nice 19)
- A: n=1..26 took about 160 s in total. n=27 took about 315 s and 6.3 GB RAM.
- B: each n <= 19 took under 11 s. n=20 took 38 s, n=21 94 s, n=22 351 s, n=23 541 s, and n=24 3585 s (788 MB RAM). n=25 (about 2 h) was not run.

## Agreement table (A == B, exact)
| n | a(n) | A | B |
|---|------|---|---|
| 13 | 3994998436 | yes | yes |
| 14 | 180473355920 | yes | yes |
| 15 | 6114639226800 | yes | yes |
| 16 | 465904151957920 | yes | yes |
| 17 | 26624630345349136 | yes | yes |
| 18 | 3422048076740462480 | yes | yes |
| 19 | 329875369750496052300 | yes | yes |
| 20 | 71525763221287897903500 | yes | yes |
| 21 | 11631517400625923985305625 | yes | yes |
| 22 | 4254840960508487045451825000 | yes | yes |
| 23 | 1167324368072985227405670750000 | yes | yes |
| 24 | 720428791920558617462950575000000 | yes | yes |

## Known-term check
Both methods reproduce the OEIS values a(1)..a(12) exactly. All 24 values from each method also match exactly the product formula (Robbins' conjecture, proved by Kuperberg for even n and by Razumov-Stroganov for odd n): a(2k) = a(2k-1)*(4/3)*C(3k,k)/C(2k,k) and a(2k+1) = a(2k)*C(3k,k)/C(2k,k).

## Caveats
- A proven closed-form product formula exists, so these terms follow from the formula. The value of the computation is independent enumerative confirmation, not new mathematics.
- Method A also produced a(25), a(26) and a(27). They match the formula, but method B did not compute them. They are **not** certified here and are not in terms.txt.
- Method A's correctness at large n depends on the CRT bound. The modulus (about 2^189) exceeds a(24), which is about 2^109.
- terms.txt contains n=1..24 (b-file format). It is the known terms plus the 12 certified new terms.
