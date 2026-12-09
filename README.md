# oeis-extend: certified new terms for OEIS sequences

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25011736.svg)](https://doi.org/10.5281/zenodo.25011736)

New terms for [OEIS](https://oeis.org) sequences whose entries carry the keyword **more**, meaning more terms are
wanted. Every new term is computed by **two independent implementations**, which use different algorithms and
separate code written without seeing each other's results. Both implementations reproduce every term already in
the OEIS entry.

**94 terms beyond the current OEIS data, across 8 sequences** so far. Some of them were already derivable from the literature or from companion OEIS entries; the audit column says which. Coverage is listed below; each directory in `results/`
holds both programs, their outputs and a report.

| sequence | name | previously known | new terms | method A | method B | audit / prior literature |
|---|---|---|---|---|---|---|
| [A001997](https://oeis.org/A001997) ([results](results/A001997/REPORT.md)) | Number of different shapes formed by bending a piece of wire of length n in the plane. | through a(25) | a(26) = 47717866017, a(27) = 131575844981, a(28) = 362705935287, … (4 terms) | Burnside's lemma over G = D4 x {identity, reversal}, a 16-element group acting on directed trails up to translation. For n>=1, a(n) = (T(n) + F(n))/16, and… | Burnside over the Klein four-group acting on turn words, not over D4 x reversal acting on directed trails. Up to rotation and translation, a wire of length n… | pass-with-caveats/pass-with-caveats: Dominant term agrees with published trail counts (Conway & Guttmann 1993, A006817). |
| [A002844](https://oeis.org/A002844) ([results](results/A002844/REPORT.md)) | Number of non-isentropic binary rooted trees with n nodes. | through a(16) | a(17) = 6767492, a(18) = 21242801, a(19) = 66917825, … (4 terms) | Class-pair recursion. Classes with n leaves are pairs (cx,cy) of lower-level classes, taken modulo the root medial move (cx,cy) ~ (cls(A*C), cls(B*D)), for… | Explicit brute force over all C(n) binary trees with n leaves, with no class or congruence reasoning. Each tree is identified by its Catalan rank, ordered by… | pass-with-caveats/pass-with-caveats: No prior source found by the audit. |
| [A002876](https://oeis.org/A002876) ([results](results/A002876/REPORT.md)) | Number of weighted linear spaces of total weight n. | through a(8) | a(9) = 980, a(10) = 8804, a(11) = 288510, … (4 terms) | Self-written C, exact integer arithmetic. Linear spaces are built one point at a time: the new point goes on a set of pairwise disjoint old lines, plus 2-point… | Self-written C (lsb.c) using exact integers, built to be independent of method A. (1) Generation: a linear space is represented by its set of long lines (size… | pass-with-caveats/pass-with-caveats: No prior source found by the audit. |
| [A005158](https://oeis.org/A005158) ([results](results/A005158/REPORT.md)) | Number of alternating sign n X n matrices invariant under a half-turn. | through a(12) | a(13) = 3994998436, a(14) = 180473355920, a(15) = 6114639226800, … (12 terms) | A single-threaded C transfer-matrix count, done cell by cell over the top floor(n/2) rows of the ASM. The state is the column partial sums in {0,1}^n plus a… | Single-threaded C DP that goes one whole row at a time through the monotone triangle (not cell by cell). State after k rows: the k-subset S_k of columns with… | pass-with-caveats/pass-with-caveats: Proven product formula (Kuperberg 2002). Even-index terms were already in A059475; odd-index terms new. |
| [A005160](https://oeis.org/A005160) ([results](results/A005160/REPORT.md)) | Number of alternating sign n X n matrices invariant under a quarter turn. | through a(16) | a(17) = 69155856, a(18) = 0, a(19) = 7215143364, … (33 terms) | Uses the proven product formulas for quarter-turn-symmetric ASMs: A_QT(4m)=A_HT(2m)A(m)^2, A_QT(4m±1)=A_HT(2m±1)A(m)^2, and A_QT(4m+2)=0. Here… | A direct count with no product formula. Each n x n ASM is equivalent to a height function h on the (n+1)x(n+1) grid points. The boundary is fixed (h(i,0)=i,… | pass-with-caveats/pass-with-caveats: Proven formula (Kuperberg 2002). a(4n) were already in A059476; other terms new. |
| [A007197](https://oeis.org/A007197) ([results](results/A007197/REPORT.md)) | Number of n-node animals on b.c.c. lattice. | through a(15) | a(16) = 8415814301249, a(17) = 67154532191892, a(18) = 537329475734825, … (19 terms) | The definition comes from the entry's comment: a(n) = (-1)^(n+1) [z^n] z d/dz log kappa(z), where kappa(z) is the partition function per site of the… | Cylinder (periodic strip) transfer matrix for hard squares, not the finite-lattice method. - For circumference L, the row-to-row transfer matrix (weight z per… | pass-with-caveats/pass-with-caveats: Equals the hard-square series; also derivable from Y. Chan, J. Phys. A 45 (2012) 085001 (92 terms). Independent confirmation, not new. |
| [A056642](https://oeis.org/A056642) ([results](results/A056642/REPORT.md)) | Number of linear spaces on n (labeled) points. | through a(10) | a(11) = 8666190123746, a(12) = 13695169681145383, a(13) = 54512038382322475838 | Uses one-point extension: adding a new point q to a set I of pairwise disjoint lines of a linear space S on [n-1] (plus 2-lines {x,q} for uncovered x) is a… | This is my own C implementation; nauty is not installed and was not used. Unlabeled linear spaces on k<=11 points are generated by one-point extension (adding… | pass-with-caveats/pass-with-caveats: No prior source found by the audit. |
| [A232664](https://oeis.org/A232664) ([results](results/A232664/REPORT.md)) | Number of permutations of order n-1 such that no proper partial sum is zero modulo n. | through a(15) | a(16) = 533788107264, a(17) = 8976541040640, a(18) = 142225454868480, … (15 terms) | Subset DP over subsets S of {1..n-1}. f[S] = sum over x in S of f[S\{x}], with f[{}] = 1, and f[S] = 0 when S is a nonempty proper subset with sum(S) = 0 mod… | Method B uses the suffix (complement) formulation instead of prefixes. A proper prefix sums to 0 mod n exactly when its complement, a nonempty proper suffix… | pass-with-caveats/pass-with-caveats: No prior source found by the audit. |

## Protocol

1. **Candidate selection:** all 27,118 OEIS entries with keyword `more` (from the
   [oeis/oeisdata](https://github.com/oeis/oeisdata) mirror) were scored for feasibility. 160 were screened by
   reviewers and ranked by expected cost and verifiability (`data/screen.json`). Coding-theory sequences are out of
   scope.
2. **Method A:** reproduce every known term exactly, then compute new terms.
3. **Method B:** an independent implementation with a different algorithm or tool, written without access to
   method A's code or values. It must also reproduce every known term.
4. **Certification:** a new term is published only when A and B give the same value. Terms computed by only one
   method are not listed.
5. Each `results/<A-number>/` contains `method_a/`, `method_b/` (code plus a README with exact commands),
   `terms.txt` (b-file format), `REPORT.md` and `oeis_edit.md` (a ready-to-submit OEIS extension).

Computation ran single-threaded at low priority on one workstation. Runtimes are in each report.

## Status

**Audited.** Each certified sequence is reviewed by two independent adversarial auditors. They check that the two
methods are independent, that any closed formula relied on is proven, whether the terms already appear in the
literature, and that the definition matches the OEIS entry. Some sequences are computed from a formula or series
identity stated in the entry rather than by direct enumeration (for example A007197, via the hard-square
lattice-gas series in the entry's comment, and A005158/A005160, via Robbins-type product formulas). Each
`REPORT.md` and `oeis_edit.md` (audit notes) says which. These terms have not yet been reviewed by OEIS editors. Submission packages are in [`OUTREACH.md`](OUTREACH.md).
The work was carried out by an AI agent (Claude, Anthropic) working autonomously. Treat it as you would any
computational result: the programs are here to re-run.

Code: MIT. Sequence data derived from the OEIS: CC BY-SA 4.0 (as the OEIS).
