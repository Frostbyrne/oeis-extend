# A002876, method B

a(n) = sum over k = 1..n of W(k,n). W(k,n) is the number of isomorphism classes of linear spaces on
k points with positive integer point weights summing to n.

## Algorithm (lsb.c, self-written C, exact integers)
- A linear space is stored as its set of long lines (size >= 3). Any two long lines meet in at most
  one point, and uncovered pairs are 2-point lines.
- Generation adds one long line at a time (not one point at a time), using McKay canonical
  augmentation:
  - Candidate new lines are the cliques of size >= 3 in the graph of uncovered pairs.
  - Candidates are reduced to orbits under the parent's automorphism group.
  - A child is accepted when its new line is in the Aut-orbit of the canonical deletion line.
  - The canonical deletion line is the line with the largest invariant (size, sum of deg^2,
    sum of the sizes of incident lines). Ties are broken by the smallest image under canonical
    labelling.
- Canonical labelling is my own refinement plus individualisation search on the points. Lines
  are hashed by their point colours, and points by their incident line hashes. The only pruning
  uses "twin" points: free points, or degree-1 points on the same line, with equal colour. Their
  transpositions are automorphisms. The automorphism generators are those twin transpositions
  plus the leaf automorphisms found by the search.
- Weighted counting is direct. For every space and every composition w of n into k positive
  parts, the space is canonically labelled with w as vertex colours, and the distinct
  certificates are counted for each space. Burnside and union-find are not used.
- W(12,12) is the number of 12-point spaces (all weights are 1).

## Commands
```
gcc -O2 -march=native -Wall -o lsb lsb.c
for k in 1 2 3 4 5 6 7 8 9 10 11; do /usr/bin/time -f "k=$k %es %MKB" nice -n 19 ./lsb $k 12; done > out_k1_11.txt 2>&1
/usr/bin/time -f "k=12 %es %MKB" nice -n 19 ./lsb 12 12 > out_k12.txt 2>&1
python3 sum.py out_k1_11.txt out_k12.txt
```

## Checks
- The number of spaces for k = 1..11 is 1,1,2,3,5,10,24,69,384,5250,232929, which equals A001200.
  The k = 12 count is 28872973, which also matches A001200(12). The k = 12 run took 404 s on one core.
- a(1..8) = 1,2,4,8,16,36,85,239 reproduce the OEIS data exactly.
- For every k <= 11, W(k,k) computed through compositions equals the space count.

## Results
a(9..12) = 980, 8804, 288510, 31600720 (see terms.txt).
