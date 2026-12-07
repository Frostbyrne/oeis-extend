# A007197, method B: cylinder (periodic-strip) transfer matrix

Definition used (from the entry's comment): a(n) = (-1)^(n+1) [z^n] z d/dz log kappa(z),
where kappa is the partition function per site of hard squares (nearest-neighbour exclusion on Z^2).

The method differs from method A, which used the finite-lattice method on open rectangles.
- The lattice is an infinite cylinder of circumference L with periodic boundary. The row-to-row
  transfer matrix T(z) (weight z per occupied site) is applied site by site. Intermediate states are
  (prefix of new row, suffix of old row). The prefix is ordered recursively on its last bit and the
  suffix recursively on its first bit, so every step is a block copy/add/shift with no ranking.
  The cyclic constraint on the new row is applied as a filter at the end of each row. A permutation
  then maps the prefix order to the suffix order.
- The dominant eigenvalue Lambda_L(z) comes from power iteration with series coefficients:
  Lambda = v_K[empty] / v_{K-1}[empty], with K = L+4. The driver asserts that K-1 and K give
  identical results, i.e. the iteration has converged.
- (1/L) log Lambda_L equals log kappa through z^(L-1): a cluster that wraps around the cylinder needs at least L particles.
  This is checked empirically: every overlapping term agrees across all L that were computed.
- Arithmetic is exact modular. cyl.c built as cyl64 uses mod 2^64, and built with -DMODP it uses
  mod 2^61-1 (drive.py does the CRT). Built with -DW32 it stores 32-bit elements and runs once
  for each of 2^32, 4294967291, 4294967279 and 4294967231 (drive32.py does the CRT, ~2^128).
  With -DW16 it stores 16-bit elements and runs for 2^16 and 7 primes below 2^16 (W=16 env in drive32.py).
  The driver asserts that the CRT value X is divisible by L and well inside the range.

## Commands
    gcc -O3 -march=native -o cyl64 cyl.c
    gcc -O3 -march=native -DMODP -o cylp cyl.c
    gcc -O3 -march=native -DW32 -o cyl32 cyl.c
    gcc -O3 -march=native -DW16 -o cyl16 cyl.c
    nice -n 19 python3 drive.py L > out_L{L}.txt        # L = 16,20,24,26,28,30,32
    for i in 0 1 2 3; do nice -n 19 python3 drive32.py L run $i; done   # each mod a separate run
    nice -n 19 python3 drive32.py L combine > out_L{L}.txt              # L = 33, 34
    for i in 0 1 2 3 4 5 6 7; do W=16 nice -n 19 python3 drive32.py 35 run $i; done
    W=16 nice -n 19 python3 drive32.py 35 combine > out_L35.txt

out_L{L}.txt gives a(1..L-1). L=16 reproduces all 15 known terms.

## Results
terms.txt holds a(16)..a(34). Every term n <= 33 was obtained independently from at least two
circumferences L > n+1 and they agree; a(34) comes from L=35 only. In every case the top term of
width L was later confirmed by width L+1 (L=32,33,34). The 64-, 32- and 16-bit builds give identical
output at L=24.
Timings (single core, nice 19): L=32 716 s (2 moduli); L=33 ~930 s (4x32-bit); L=34 ~1750 s
(4x32-bit, 5.3 GB); L=35 ~2700 s (8x16-bit, ~330 s each, 4.7 GB). The next term (L=36) would need
about 6.6 GB RAM and ~75 min in total, so I stopped at a(34).
Files helix*.c, dirbcc.c, crt.py, assemble.py and out/ predate this run (an earlier attempt in
this directory). They are not used by the method described here.
