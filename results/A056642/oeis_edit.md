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


## Audit notes (adversarial review, 2 independent auditors; include the caveats below in the submission comment)

Verdicts: pass-with-caveats, pass-with-caveats

- Caveat: Both programs come from the same contributor and use the same one-point-extension approach: the new point joins a set of pairwise disjoint lines, and D(T), the number of sets of disjoint lines, is used to get the next term. They differ in canonical-form code, in how they count (labeled-weight propagation versus n!/|Aut| orbit counting with canonical augmentation), and in how a(13) is obtained: an inclusion-exclusion closed form over 11-point classes, checked by direct enumeration for every class, versus a direct sum over all 28872973 12-point classes. Before submitting, fill in the contributor name in the %E line.
- Caveat: a(11)-a(13) come from two independently written C programs by the same contributor. Both use the elementary one-point-extension bijection a(n+1) = Sum_{S} D(S), where S runs over the labeled linear spaces on n points and D(S) is the number of sets of pairwise disjoint lines in S. Program B gets a(13) by a direct sum over all 28872973 isomorphism classes on 12 points. This reproduces the A001200 count from Betten & Betten (1999). Program A uses an inclusion-exclusion formula over the 11-point classes, checked class by class against direct enumeration. The %E placeholder must be filled in.
- Prior literature: None found. The values 8666190123746, 13695169681145383 and 54512038382322475838 do not appear anywhere in the local oeisdata mirror (grep), and a web search for "8666190123746" returned no relevant hits. The entry's existing data stops at a(10), added by Gordon Royle in 2006. The unlabeled counts up to 12 points (A001200, from the Betten & Betten enumeration) are known, but I found no published labeled totals for n >= 11. I did not check the Dukes thesis tables or Batten-Beutelspacher, so a labeled a(11) in those sources cannot be fully ruled out.
- Prior literature: None found. Exact-string web searches for 8666190123746, 13695169681145383 and 54512038382322475838 returned no relevant hits. Kwan, Sah & Sawhney, "Enumerating matroids and linear spaces" (arXiv:2112.03788, 2024) gives only asymptotics. Betten & Betten, "Linear spaces with at most 12 points" (J. Combin. Des. 7 (1999) 119-145) gives the unlabeled count 28872973 for n=12 (A001200). I found no labeled totals in the sources I could reach, but I could not read the full text of that paper. It is worth citing as the source of the unlabeled class counts used as a cross-check.
