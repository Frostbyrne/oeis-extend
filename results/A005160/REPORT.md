# A005160: extension to n = 49

## Definition
a(n) = number of n X n alternating sign matrices invariant under a quarter turn (90-degree rotation). Offset 1.

## Methods
**A (method_a/).** Proven product formulas: A_QT(4m) = A_HT(2m) A(m)^2, A_QT(4m+-1) = A_HT(2m+-1) A(m)^2, A_QT(4m+2) = 0, with
A(m) = prod_{i<m} (3i+1)!/(m+i)!, A_HT(2m) = prod_{i<m} (3i)!(3i+2)!/((m+i)!)^2, A_HT(2m+1) = A_HT(2m) m!(3m)!/((2m)!)^2.
Exact Fraction arithmetic; each value asserted integral. qt.py asserts the 16 known terms; brute.py enumerates ASMs with a rotation check and confirms n = 1..7.

**B (method_b/).** Direct count, no product formula. ASMs correspond to height functions on the (n+1)x(n+1) grid with fixed boundary and +-1 steps; quarter-turn invariance is h(j,n-i) = n - h(i,j). The grid is split into concentric rings, each determined by one side of length n-2k (the state). A cell-by-cell transfer matrix enforces all neighbour constraints, the twisted closure, and for even n the centre value n/2. Three implementations: ring.py, frontier.py (Python ints) and qtasm.cpp (128-bit state keys, sort-and-merge, exact multi-limb counts aborting on overflow). ring.py and frontier.py agree on 1..26; frontier.py and qtasm agree on 1..33.

## Reproduce
```
cd method_a && python3 qt.py 49          # n=1..49, <1 s; asserts known terms
cd method_a && python3 brute.py          # n=1..7, ~10 s
cd method_b && nice -n 19 python3 ring.py 1 26
cd method_b && nice -n 19 python3 frontier.py 1 33
cd method_b && g++ -O2 -march=native -o qtasm qtasm.cpp && nice -n 19 ./qtasm 1 33
cd method_b && for n in $(seq 34 49); do nice -n 19 ./qtasm $n $n; done
```

## Runtimes (single core, nice 19)
- A: qt.py to n=60 under 1 s; brute.py to n=7 about 10 s.
- B: n <= 40 under 35 s each; n=44 218 s, 45 299 s, 47 340 s, 48 780 s, 49 1425 s (peak 37.5M states, about 6 GB). n=50 ran out of memory.

## Known-term check
Both methods reproduce a(1)..a(16) of the OEIS entry exactly (1, 0, 1, 2, 3, 0, 12, 40, 100, 0, 1225, 6860, 28812, 0, 1037232, 9779616).

## Agreement table (new terms)
`diff` of method A output (qt.py 49) and method B terms.txt: identical for n = 1..49.

| n | a(n) | A = B |
|---|------|-------|
| 17 | 69155856 | yes |
| 18 | 0 | yes |
| 19 | 7215143364 | yes |
| 20 | 114640611228 | yes |
| 21 | 1366133950467 | yes |
| 22 | 0 | yes |
| 23 | 410447355784752 | yes |
| 24 | 10995014015567296 | yes |
| 25 | 220899827040033856 | yes |
| 26 | 0 | yes |
| 27 | 190464942605452001344 | yes |
| 28 | 8604220484134405095680 | yes |
| 29 | 291520617102316032787200 | yes |
| 30 | 0 | yes |
| 31 | 719859277199231464725580800 | yes |
| 32 | 54849585336544518476372715520 | yes |
| 33 | 3134442842039917136622868489216 | yes |
| 34 | 0 | yes |
| 35 | 22136886653162756496439814072377600 | yes |
| 36 | 2845241019832977820277705514596768000 | yes |
| 37 | 274272865955958376645887641885026680000 | yes |
| 38 | 0 | yes |
| 39 | 5535020988408267623645543433193424667000000 | yes |
| 40 | 1200139922362764777157943140382976769515000000 | yes |
| 41 | 195166717018598059988211798382480908791756250000 | yes |
| 42 | 0 | yes |
| 43 | 11247041639832367564537671809353959523075137978515625 | yes |
| 44 | 4114198672920192200476699513525198072686857637890625000 | yes |
| 45 | 1128738867226503504589872390639016194811315639699218750000 | yes |
| 46 | 0 | yes |
| 47 | 185657322202090479511953306662481581750563649768442187500000000 | yes |
| 48 | 114580731802983529346393150587806138668482874925741093750000000000 | yes |
| 49 | 53036195710408451712910010377914157206332662529986910156250000000000 | yes |

## Caveats
- Method A depends on the proven formulas; it is not independent of the literature, only of method B's code. Method B is the formula-free check.
- Certified range ends at n=49. Method A gives values for n = 50..60, but B did not reach them, so they are not submitted. a(50) = 0 follows from n = 2 mod 4 but was not computed by B.
- qtasm.cpp limb-width heuristic was changed after n=44 (affects memory only; overflow aborts). The new build reproduced n=1..33.
- Zeros at n = 2 mod 4 are a known structural property; B computes them directly up to n=46.
- terms.txt is in b-file format (offset 1), n = 1..49.
