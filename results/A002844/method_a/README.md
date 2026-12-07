# A002844, method A: class-pair recursion with union-find

The medial law (AB)(CD) ~ (AC)(BD) generates a congruence. A class with n leaves
(n >= 2) is a pair (cx, cy) of classes with i and n-i leaves, taken modulo the root
move (cx, cy) ~ (cls(A*C), cls(B*D)). That move applies for every decomposition
A*B in cx and C*D in cy. The decompositions of a class are exactly the pairs that
were merged into it at its own level, so the table is complete. Every pair index
is stored in a direct array, and union-find over the pairs gives the class count.

Build and run (single-threaded):

    gcc -O2 -Wall -o medial medial.c
    (echo "1 1"; nice -n 19 ./medial 21 2>/dev/null) > terms.txt

Each level's timing is written to stderr. The output reproduces a(1)..a(16) of the
OEIS data. New terms are a(17)..a(21), and the whole run takes about 35 s wall time
with a peak RSS of about 6.3 GB. Stopping point: a(22) has about 3.1e9 pairs, so it
needs roughly 17 GB of RAM. That was not attempted on this shared machine. Time is
not the limit, since it would take only a few minutes.
