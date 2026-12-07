# A056642: new terms a(11)-a(13)

**Definition.** a(n) is the number of labeled linear spaces on n points, i.e. the number of partitions of the edge set of K_n into cliques (lines of size >= 2, any two points on exactly one line). Offset 1.

## Methods (independent implementations, both in C, no nauty)
- **Method A** (`method_a/ls.c`). Uses one-point extension: a linear space on [n-1] plus a set I of pairwise disjoint lines joined by the new point (and 2-lines for the remaining points) gives a bijection onto linear spaces on [n]. Iso classes up to 11 points are found with the program's own canonical form (partition refinement + individualization, pruned by transposition automorphisms). Labeled weights are propagated, w_T = sum of w_S over (S,I) with S+I ~ T, so no automorphism groups are used. a(12) = sum w_S D(S) over 11-point classes (D = number of disjoint-line sets, from a subset DP h). a(13) = sum_S w_S sum_I D(S+I), reduced by inclusion-exclusion to sum_R s(R)[h(R)^2 + sum_{L subset R} h(R\L)^2 + sum_{x in R} h(R\x)^2]. Mode `./ls 11 1` checks this closed form against direct enumeration for every class.
- **Method B** (`method_b/lin.c`, `lin2.c`). Also uses one-point extension, but with a hash set of canonical forms from its own nauty-style search (colour refinement, automorphism pruning, back-jumps). |Aut| is computed by orbit-stabilizer, and a(k) = sum k!/|Aut|. Level 12 is streamed by McKay canonical augmentation, and a(13) = sum over all 28,872,973 12-point classes of D(T)*12!/|Aut T| (memoized subset recursion for D). The run was split into 4 shards by parent index and combined by `combine.py`.

Both methods use exact unsigned 128-bit integers.

## Reproduce
    cd method_a; gcc -O2 -march=native -o ls ls.c; nice -n 19 ./ls 11; nice -n 19 ./ls 11 1
    cd method_b; gcc -O2 -march=native -o lin2 lin2.c
    nice -n 19 ./lin2 12 0 40000 > s1.log 2> s1.err
    nice -n 19 ./lin2 12 40000 100000 > s2.log 2> s2.err
    nice -n 19 ./lin2 12 100000 160000 > s3.log 2> s3.err
    nice -n 19 ./lin2 12 160000 232929 > s4.log 2> s4.err
    python3 combine.py
    (alternatively: gcc -O2 -march=native -o lin lin.c; ./lin 12)

## Runtimes (shared machine, nice 19, single core)
- A: `./ls 11` about 2 min 51 s wall, 104 s CPU, 65 MB RAM. `./ls 11 1` (full check) took 1098 s.
- B: `lin 10` 2 s; `lin 11` about 1 min; level-12 shards 25+10+7+5 min wall (about 20 CPU-min). About 379M extensions processed, 32.3M accepted.

## Agreement
| n | Method A | Method B | match |
|---|---|---|---|
| 11 | 8666190123746 | 8666190123746 | yes |
| 12 | 13695169681145383 | 13695169681145383 | yes |
| 13 | 54512038382322475838 | 54512038382322475838 | yes |

## Known-term check
Both methods reproduce the existing a(1)-a(10) = 1, 1, 2, 6, 32, 353, 8390, 433039, 50166354, 13480967630 exactly. Both reproduce the class counts 1,1,2,3,5,10,24,69,384,5250,232929 of A001200. B also gives 28872973 for 12 points, which matches A001200.

## Caveats
- The methods are independent implementations, but they share the one-point-extension idea and the same author and environment. They differ in canonical-form code, in counting (weight propagation vs. orbit counting), and in how a(13) is obtained (inclusion-exclusion over 11-point classes vs. direct sum over 12-point classes).
- a(13) from A relies on a closed form. That form was checked against direct enumeration at every class for L <= 11, but it is still a derived formula.
- B's level-12 result is a sum of 4 sharded runs combined by a script.
- a(14) was not attempted.
- The PROG entry was omitted because the programs are too long.
