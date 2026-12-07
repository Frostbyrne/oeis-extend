# A002876, method A: weighted linear spaces of total weight n

Definition used: a(n) = sum over k, sum over linear spaces S on k points (up to isomorphism),
of the number of Aut(S)-orbits of weight vectors (w_1..w_k), w_i >= 1, sum = n.
This reproduces all known terms a(1..8) = 1,2,4,8,16,36,85,239.

`wls.c` is self-contained C. nauty is not installed, so the program uses its own canonical labelling: partition refinement, individualisation, and automorphism pruning in the style of nauty.
- Generation adds one point at a time. A new point lies on a set of pairwise disjoint old lines and is joined by 2-point lines to every point not on those lines.
- Default mode removes isomorphs with a global hash set of canonical certificates.
- `-c` uses McKay canonical augmentation instead. It applies a cheap invariant filter, then checks the canonical-deletion-point orbit, then dedupes siblings. No global storage is needed.
- Weight orbits are counted by union-find over compositions, using the automorphism generators found during canonical labelling.
- `-x X` is an independent cross-check. For every n <= X, it canonicalises each weighted space (points coloured by weight) and counts the distinct ones.
- `-n` counts the spaces at the last level k = KMAX without storing them. In that case k = n contributes A001200(n), because all weights are 1.

Checks:
- The number of linear spaces on k points, 1,1,2,3,5,10,24,69,384,5250,232929 for k = 1..11, matches A001200.
- Both generation modes give the same counts.
- The orbit count and the direct weighted dedupe agree for n <= 11.

Commands (single core):

    gcc -O2 -march=native -o wls wls.c
    nice -n 19 ./wls 11 11 -x 11        # global-hash mode + cross-check, ~55 s
    nice -n 19 ./wls 11 11 -c -x 10     # canonical augmentation + cross-check, ~8 s
    nice -n 19 ./wls 12 12 -c -n > run12.out 2> run12.log   # a(12); counts 12-point spaces

The run times and results are in `run12.log` and `run12.out`. The terms are in `terms.txt`.
a(13) would require the weight-orbit counts for all of the roughly 2.9e7 spaces on 12 points, plus A001200(13), the number of spaces on 13 points, which is several orders of magnitude larger. That is far beyond the 75-minute limit, so the computation stops at a(12).
