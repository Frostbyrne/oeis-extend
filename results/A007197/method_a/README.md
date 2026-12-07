# A007197 — method A (finite-lattice method for hard squares)

Definition used (from the entry's %C line): rho(z) = z d/dz log kappa(z), where kappa is the
partition function per site of the hard-square lattice gas (nearest-neighbour exclusion on Z^2).
Then a(n) = (-1)^(n+1) [z^n] rho(z).

Method: Enting's finite-lattice method. log kappa ≈ sum over rectangles w x l with
s-3 <= w+l <= s of weights +1,-3,+3,-1 (for w+l = s, s-1, s-2, s-3) times log Z_{w x l}.
Z_{w x l} (free boundaries) comes from a site-by-site transfer matrix along the longer side.
States are no-adjacent bit strings, indexed by Zeckendorf rank. We compute z Z'/Z directly, which
has integer coefficients. Every cumulant cluster with k sites has a bounding box with w+h <= k+1,
so the result is exact through z^(s-1).
All arithmetic is done mod 5 primes near 2^62. The result is reconstructed by CRT from 4 of them
and checked against the 5th (an assert in run.py).

Commands:
    gcc -O3 -march=native -o flm flm.c
    nice -n 19 python3 run.py 50 > out_s50.txt   # ~3 min, terms 1..49
    (s=58 run was started but had not finished when results were reported; terms.txt = out_s50.txt)
Checks: terms 1..15 equal the OEIS data. Independent runs at s=30, 34 and 50 agree on their
common ranges.
