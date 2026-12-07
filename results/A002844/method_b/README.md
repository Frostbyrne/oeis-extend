# A002844 method B: brute force over explicit trees

`brute.c` gives every binary tree with n leaves its Catalan rank, from 0 to C(n)-1.
Trees are ordered by left-subtree size, then by left rank, then by right rank.
For each tree it decodes the rank into an explicit node list. At every internal
node of the form (A B)(C D) it computes the rank of the whole tree with that node
rewritten to (A C)(B D). The rank changes by (newSubRank - oldSubRank) * multiplier,
where the multiplier is the product of C(right sibling size) over the ancestors
whose path goes left. The two ranks are then joined in a uint32 union-find array
of size C(n), and a(n) is the number of roots.

The method uses no class or congruence reasoning. It is a plain connected-components
count over all single-step medial rewrites at every node. The rewrite is an
involution at a fixed node, so each edge is united once, from its smaller endpoint.

Commands:

    gcc -O2 -o brute brute.c
    nice -n 19 ./brute 16        # prints n a(n) for n=1..16 (matches OEIS), about 8 s
    nice -n 19 ./brute 18 17     # n=17,18: about 1.5 min
    nice -n 19 ./brute 19 19     # n=19: about 5 min, 1.9 GB RAM
    nice -n 19 ./brute 20 20     # n=20: 7 GB RAM

n=21 would need C(20) = 6.56e9 entries (more than 32 bits, at least 33 GB), so it is out of reach.
