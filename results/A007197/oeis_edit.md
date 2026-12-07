# OEIS edit for A007197

## DATA (append a(16)-a(23); 251 characters)
1,5,31,209,1476,10739,79780,601905,4595485,35419710,275109858,2150537435,16901814190,133452123796,1057920031536,8415814301249,67154532191892,537329475734825,4309891197881968,34645390262565934,279053008719294358,2251703565578609928,18199124231586214680

The certified terms run to a(34). That does not fit in the data field, so a b-file for n = 1..34 (terms.txt in this directory) will be uploaded.

## %E line
%E A007197 a(16)-a(34) from <contributor name>, Dec 07 2026

## PROG
No PROG entry is proposed. The shorter program is method A: flm.c (77 lines of C) plus the Python driver run.py (36 lines), with multi-prime CRT. That is too long for a PROG field. The code can be supplied as a link if the editors want it.

## Comment for the editors
The new terms were computed from the definition in the entry's %C line: a(n) = (-1)^(n+1) [z^n] z d/dz log kappa(z), where kappa is the hard-square partition function per site (Baxter, Enting & Tsang 1980). Two programs written separately compute them, and they agree exactly on a(16)-a(34):
(A) Enting's finite-lattice method on open w x l rectangles, with transfer matrices per rectangle. It is exact through z^(s-1), and s = 50 was used.
(B) A transfer matrix on a periodic cylinder of circumference L, where the dominant eigenvalue comes from power iteration on power series. It is exact for n <= L-1, and L = 16..35 was used.
Both use exact modular arithmetic with CRT reconstruction and a consistency check on the redundant modulus or range. Both reproduce all 15 existing terms.
Method A also produced a(35)-a(49). These have not been checked independently, so they are not submitted.
Note: we did not verify the identification in the name (b.c.c. lattice animals) independently. The terms were computed from the hard-square definition in the %C line. That this definition reproduces a(1)-a(15) supports the identification.
