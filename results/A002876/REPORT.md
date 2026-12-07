# A002876: new terms a(9)-a(12)

## Definition
Number of weighted linear spaces of total weight n. Equivalently,
a(n) = sum over k = 1..n of W(k,n), where W(k,n) is the number of isomorphism classes of linear spaces
on k points with positive integer point weights summing to n.
Known terms (OEIS): a(1..8) = 1, 2, 4, 8, 16, 36, 85, 239.

## Results (certified: two independent programs agree)

| n  | Method A  | Method B  | Agree |
|----|-----------|-----------|-------|
| 9  | 980       | 980       | yes   |
| 10 | 8804      | 8804      | yes   |
| 11 | 288510    | 288510    | yes   |
| 12 | 31600720  | 31600720  | yes   |

No terms were computed by only one method.

## Known-term reproduction
Both methods reproduce a(1..8) = 1, 2, 4, 8, 16, 36, 85, 239 exactly.
Both also reproduce the numbers of linear spaces on k points (A001200) for k = 1..11:
1, 1, 2, 3, 5, 10, 24, 69, 384, 5250, 232929. Both counted 28872973 spaces on 12 points, which is A001200(12).

## Method A (method_a/wls.c, self-written C, exact integers)
- Builds linear spaces one point at a time. The new point lies on a set of pairwise disjoint old lines and is
  joined by 2-point lines to every point not on those lines.
- Removes isomorphs with its own canonical labelling: partition refinement, individualisation, and
  nauty-style automorphism pruning. There are two modes: a global hash set of certificates, and McKay
  canonical augmentation (`-c`).
- Counts weight-vector orbits by union-find over compositions, using the automorphism generators.
- Cross-check (`-x`): canonicalises each weighted space directly. It agrees with the orbit count for n <= 11.
- a(12) = (orbit counts for k <= 11 at n = 12) + (number of 12-point spaces), because at k = n every
  weight is 1.

## Method B (method_b/lsb.c, self-written C, exact integers, written independently of A)
- Stores a space as its set of long lines (size >= 3). Builds spaces one LINE at a time by McKay canonical
  augmentation. Candidate lines are the cliques of size >= 3 in the uncovered-pair graph, reduced to orbits
  under the parent's automorphism generators. A child is accepted when its new line is in the
  Aut(child)-orbit of the canonical deletion line: the line with the largest invariant (size, sum of deg^2,
  sum of incident line sizes), with ties broken by the smallest canonical image.
- Uses its own canonical labelling: refinement plus individualisation. The only pruning is by twin-point
  transpositions.
- Weighted count is direct: for each space and each composition of n into k parts, the space is
  canonically labelled with the weights as colours, and distinct certificates are counted. It does not
  use Burnside or union-find.
- W(12,12) = the number of 12-point spaces. As an internal check, W(k,k) equals the space count for all k <= 11.

## Commands to reproduce
Method A:
```
cd method_a
gcc -O2 -march=native -o wls wls.c
nice -n 19 ./wls 11 11 -x 11        # hash mode + cross-check
nice -n 19 ./wls 11 11 -c -x 10     # canonical augmentation + cross-check
nice -n 19 ./wls 12 12 -c -n > run12.out 2> run12.log   # a(12)
```
Method B:
```
cd method_b
gcc -O2 -march=native -Wall -o lsb lsb.c
for k in 1 2 3 4 5 6 7 8 9 10 11; do /usr/bin/time -f "k=$k %es %MKB" nice -n 19 ./lsb $k 12; done > out_k1_11.txt 2>&1
/usr/bin/time -f "k=12 %es %MKB" nice -n 19 ./lsb 12 12 > out_k12.txt 2>&1
python3 sum.py out_k1_11.txt out_k12.txt
```

## Runtimes (single core, nice 19)
- Method A: a(1..11) with the cross-check took about 55 s in hash mode and about 8 s in canonical-augmentation mode.
  a(12) took 626 s CPU.
- Method B: k <= 11 with weights up to n = 12 took about 13 s in total (11.5 s of that was k = 11).
  The k = 12 space count took 404 s. Memory use stayed under 5 MB.

## Caveats
- The two programs were written separately, but by the same author (an AI agent) in the same session context.
  They use different generation strategies (point-wise versus line-wise) and different weighted-counting
  methods (orbits by union-find versus direct canonical dedupe). Neither uses nauty or other external software.
- Both programs use the same definition of the sequence. Both reproduce a(1..8), and both agree with
  A001200 up to k = 12. This supports the definition, but neither program checks it against the
  original source independently.
- a(13) was not attempted. It needs weight-orbit counts for all ~2.9e7 spaces on 12 points, plus A001200(13).
