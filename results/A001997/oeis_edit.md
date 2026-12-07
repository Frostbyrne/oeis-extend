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
