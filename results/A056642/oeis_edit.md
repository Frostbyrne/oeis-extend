# OEIS edit for A056642

%S A056642 1,1,2,6,32,353,8390,433039,50166354,13480967630,8666190123746,
%T A056642 13695169681145383,54512038382322475838

DATA (paste into the data field, 112 characters):

1, 1, 2, 6, 32, 353, 8390, 433039, 50166354, 13480967630, 8666190123746, 13695169681145383, 54512038382322475838

%E A056642 a(11)-a(13) from <contributor name>, Dec 07 2026

PROG: none added. Both programs are standalone C files of about 11-14 KB (method A ls.c is 11.6 KB), which is too long for a PROG entry. They can be provided on request or as an attached file.

## Comment for the editors

a(11)-a(13) were computed by two independently written C programs. Neither uses nauty; each has its own canonical-form code. Both generate isomorphism classes of linear spaces by one-point extension (the new point joins a set of pairwise disjoint lines).
(A) propagates labeled weights over classes on up to 11 points without computing automorphism groups. It gets a(12) from the 11-point classes via the count of disjoint-line sets, and a(13) by an inclusion-exclusion formula. That formula was checked against direct enumeration for every class.
(B) uses orbit counting n!/|Aut|. It streams all 28872973 classes on 12 points (canonical augmentation) and sums D(T)*12!/|Aut T| for a(13).
Both reproduce a(1)-a(10) exactly, and both reproduce the class counts of A001200 (B also reproduces 28872973 for n=12). All arithmetic is exact 128-bit integer. The two programs agree on a(11), a(12) and a(13).
