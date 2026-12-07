# A005158 (half-turn symmetric ASMs), method B

Independent of method A: none of A's code or results were read.

## Algorithm
`htasm_rows.c` is a DP that goes **one row at a time** through the monotone triangle. It does not work cell by cell.
- State after k rows: the k-subset S_k of columns whose column partial sum is 1 (bitmask).
- Successors: every S_{k+1} that interlaces S_k
  (s'_1 <= s_1 <= s'_2 <= ... <= s_k <= s'_{k+1}, with s' strictly increasing). They are enumerated explicitly by recursion.
- Half-turn closure after m = floor(n/2) rows, with T = complement(reverse(S_m)):
  - n even: the state counts only if T == S_m.
  - n odd: the state counts only if T (size m+1) interlaces S_m. T is the forced (m+1)-th row of the monotone triangle.
- Arithmetic is exact: 192-bit unsigned integers (three 64-bit limbs), and the program aborts on overflow.

There are two cross-checks:
- `brute.py` enumerates every n x n ASM and tests A == rot180(A) directly. It covers n <= 7.
- `formula.py` evaluates Robbins' product formula in the Hasler form. The formula is proven: Kuperberg (even n) and Razumov-Stroganov (odd n). It covers n <= 27.

## Commands
    gcc -O2 -o htasm_rows htasm_rows.c
    for n in $(seq 1 19); do nice -n 19 ./htasm_rows $n; done
    for n in 20 21 22 23; do /usr/bin/time -f "%es %MKB" nice -n 19 ./htasm_rows $n; done > run_20_23.log 2>&1
    nice -n 19 python3 brute.py 7
    nice -n 19 python3 formula.py 27 > formula_terms.txt

`terms.txt` holds only terms computed by the DP (`htasm_rows`). Each of them was compared with formula_terms.txt.
    /usr/bin/time -f "%es %MKB" timeout 4500 nice -n 19 ./htasm_rows 24 > run_24.log 2>&1

## Results
The DP reproduces the OEIS data for n=1..12 exactly. The DP values for n=1..24 (`dp_all.txt`) agree with `formula_terms.txt` for every n.
Timings on one core: n=20 38 s, n=21 94 s, n=22 351 s, n=23 541 s, n=24 3585 s (788 MB RAM).
n=25 was not attempted because the estimate is about 2 h, which is over the 75-minute cap.
Proven-formula values for n=25..27 are in `formula_terms.txt`. They are not in terms.txt because the DP did not reproduce them.
