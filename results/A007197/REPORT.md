# A007197: new terms a(16)-a(34)

## Definition
The entry's name is "Number of n-node animals on b.c.c. lattice". We computed the terms from the entry's %C line (S. Finch): a(n) = (-1)^(n+1) [z^n] rho(z), where rho(z) = z d/dz log kappa(z) and kappa(z) is the partition function per site of the hard-square lattice gas (nearest-neighbour exclusion on Z^2, activity z). See Baxter, Enting & Tsang, J. Stat. Phys. 22 (1980) 465-489.

## Method A: finite-lattice method (method_a/)
log kappa is approximated by sum over rectangles w x l with s-3 <= w+l <= s, with weights +1, -3, +3, -1 for w+l = s, s-1, s-2, s-3 and both orientations counted, times log Z_{w x l}. Z for each rectangle (free boundaries) comes from a site-by-site transfer matrix. Its states are no-adjacent bit strings indexed by Zeckendorf rank. The program computes z Z'/Z directly, which has integer coefficients. A cluster with k sites has a bounding box with w+h <= k+1, so the result is exact through z^(s-1). Arithmetic is done mod 5 primes near 2^62. Values come from CRT on 4 primes and are asserted equal to the 5-prime CRT.

## Method B: cylinder transfer matrix (method_b/)
The row-to-row transfer matrix on a periodic strip of circumference L is applied site by site. States pair a new-row prefix with an old-row suffix, so each step is a block copy, add or shift. The periodic constraint is a filter at the end of each row, followed by a reflection permutation. Lambda_L(z) mod z^L comes from power iteration with K = L+4. The program asserts that K-1 and K give identical results. Then a(n) = (-1)^(n+1) [z^n](z Lambda'/Lambda)/L for n <= L-1, because a wrapping cluster needs at least L particles. Arithmetic is exact modular with CRT: either 2^64 with 2^61-1, or four 32-bit moduli, or eight 16-bit moduli. The driver asserts L | X and checks a range margin.

## Reproduce
    cd method_a
    gcc -O3 -march=native -o flm flm.c
    nice -n 19 python3 run.py 50 > out_s50.txt          # terms 1..49

    cd method_b
    gcc -O3 -march=native -o cyl64 cyl.c
    gcc -O3 -march=native -DMODP -o cylp cyl.c
    gcc -O3 -march=native -DW32 -o cyl32 cyl.c
    gcc -O3 -march=native -DW16 -o cyl16 cyl.c
    nice -n 19 python3 drive.py L > out_L{L}.txt         # L = 16,20,24,26,28,30,32
    for i in 0 1 2 3; do nice -n 19 python3 drive32.py L run $i; done; nice -n 19 python3 drive32.py L combine > out_L{L}.txt   # L = 33, 34
    for i in 0 1 2 3 4 5 6 7; do W=16 nice -n 19 python3 drive32.py 35 run $i; done; W=16 nice -n 19 python3 drive32.py 35 combine > out_L35.txt

## Runtimes (single core, nice 19)
- A: s=50 took 173 s wall and about 200 MB RAM. Smaller s takes under 1 s.
- B: each L <= 30 took under 5 min. L=32 took 716 s, L=33 about 930 s, L=34 about 1750 s (5.3 GB) and L=35 about 2700 s (8 runs of about 330 s each, 4.7 GB).

## Known-term check
Both methods reproduce all 15 terms in the OEIS entry: A at s = 30, 34 and 50, and B at L = 16 and above.
1,5,31,209,1476,10739,79780,601905,4595485,35419710,275109858,2150537435,16901814190,133452123796,1057920031536

## Agreement table (A at s=50 vs B)
| n | method A | method B | agree |
|---|---|---|---|
| 16 | 8415814301249 | 8415814301249 | yes |
| 17 | 67154532191892 | 67154532191892 | yes |
| 18 | 537329475734825 | 537329475734825 | yes |
| 19 | 4309891197881968 | 4309891197881968 | yes |
| 20 | 34645390262565934 | 34645390262565934 | yes |
| 21 | 279053008719294358 | 279053008719294358 | yes |
| 22 | 2251703565578609928 | 2251703565578609928 | yes |
| 23 | 18199124231586214680 | 18199124231586214680 | yes |
| 24 | 147314217714986605827 | 147314217714986605827 | yes |
| 25 | 1194101104367974682951 | 1194101104367974682951 | yes |
| 26 | 9691550634184429309642 | 9691550634184429309642 | yes |
| 27 | 78751682404586079809125 | 78751682404586079809125 | yes |
| 28 | 640625076932642814505352 | 640625076932642814505352 | yes |
| 29 | 5216659686863678539921931 | 5216659686863678539921931 | yes |
| 30 | 42520251806186355336165984 | 42520251806186355336165984 | yes |
| 31 | 346886231696035312338076101 | 346886231696035312338076101 | yes |
| 32 | 2832317261519701285838004577 | 2832317261519701285838004577 | yes |
| 33 | 23143990629512333268766083003 | 23143990629512333268766083003 | yes |
| 34 | 189258748089962294194416116766 | 189258748089962294194416116766 | yes |

All 19 new terms agree. In B, each n <= 33 was obtained from at least two widths, and these agree. a(34) comes from L=35 only.

## Caveats
- The terms come from the hard-square definition in %C. We did not check the b.c.c. animal interpretation in the name independently. The match on a(1)-a(15) is consistent with it.
- In B, the bound n <= L-1 rests on a wrapping argument that was also checked empirically by agreement across widths. B's eigenvalue relies on asserted power-iteration convergence.
- Method A also gives a(35)-a(49) (method_a/terms.txt). These are not independently verified and are excluded from terms.txt and from the submission.
- terms.txt is a b-file for n = 1..34 (offset 1).
