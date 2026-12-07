# OEIS edit for A001997

## DATA (replace the existing data; 215 characters, so no b-file is required)
1,1,2,4,10,24,66,176,493,1362,3821,10660,29864,83329,232702,648182,1804901,5015725,13931755,38635673,107090666,296449133,820271143,2267225157,6264244414,17291930470,47717866017,131575844981,362705935287,999162127918

## %E line
%E A001997 a(26)-a(29) from <contributor name>, Dec 07 2026

## PROG
No PROG entry is proposed. The shorter method needs two C programs (trails2.c, 37 lines, plus fixpts.c, 38 lines) and a combining step. The other method is a 158-line C program. Neither is a reasonable size for a PROG field. The code can be supplied as a link if the editors want it.

## Comment for the editors
The new terms a(26)-a(29) were computed by two separately written programs, and the two agree exactly:
(A) Burnside over D4 x {identity, reversal} (16 elements) acting on directed trails. It uses a DFS count of directed trails (A006817) and a constrained DFS for fixed points.
(B) Burnside over the Klein four-group {id, L/R swap, reversal, reversal+swap} acting on turn words in {S,L,R}^(n-1).
Both reproduce all existing terms a(0)-a(25). Each method was also checked against its own brute-force orbit counter (not using Burnside) for n <= 10. The two methods also agree on the intermediate directed-trail counts A006817(26..29) = 763482430316, 2105208491748, 5803285527724, 15986580203460.


## Audit notes (adversarial review, 2 independent auditors; include the caveats below in the submission comment)

Verdicts: pass-with-caveats, pass-with-caveats

- Caveat: The directed-trail counts T(26..29) used in the Burnside formula match the existing A006817 terms and b-file (Conway & Guttmann 1993; Dobbelaere 2019) exactly, so the large term is externally confirmed. The new data is the Burnside fixed-point correction, (T(n) + F(n))/16, and the two programs agree on it. Both programs use Burnside's lemma (D4 x reversal on directed trails, and the Klein group on turn words), and they were written by the same contributor. Brute-force orbit counts without Burnside agree for n <= 10.
- Caveat: The directed-trail counts A006817(26..29) used in the Burnside computation agree with the published values in A. R. Conway and A. J. Guttmann, J. Phys. A 26 (1993) 1535-1552 (arXiv:hep-lat/9211063), already in A006817. Only a(26)-a(29) of A001997 are new. They are obtained via Burnside's lemma (Klein four-group / D4 x reversal) as (T(n) + fixed-point counts)/16.
- Prior literature: No source found that lists A001997 beyond a(25). There is no A001997 b-file; oeis.org returns a synthesized one. The intermediate directed-trail counts are already published. A006817 (oeisdata mirror at oeisdata/seq/A006/A006817.seq) lists terms to n=28. Its b-file https://oeis.org/A006817/b006817.txt (Andrei Zabolotskii; terms 0..30 from Bert Dobbelaere, Jan 2019; from A. R. Conway & A. J. Guttmann, J. Phys. A 26 (1993) 1535-1552, arXiv:hep-lat/9211063) gives n=0..31, including T(29)=15986580203460, T(30)=44028855864492 and T(31)=121187822490084. All match method A T.txt and 4*W from method B for n <= 29.
- Prior literature: No source outside oeis.org found for the new A001997 terms a(26..29). Web searches for the exact values returned nothing, and the MathWorld Self-Avoiding Walk page lists the sequence only to 493. The supporting directed-trail counts T(26..29) (and T(30), T(31)) are published in A. R. Conway & A. J. Guttmann, 'Enumeration of self-avoiding trails on a square lattice using a transfer matrix technique', J. Phys. A 26 (1993) 1535-1552, arXiv:hep-lat/9211063, enumeration table (n=0..31). They are also in OEIS A006817 (data through n=28, b-file to n=31, terms 0..30 confirmed by Bert Dobbelaere 2019).
