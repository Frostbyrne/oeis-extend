# OEIS edit for A005160

## %S/%T/%U (DATA)
Data field extended through a(28) to stay under about 260 characters. A b-file with n = 1..49 will be uploaded (terms.txt).

```
1, 0, 1, 2, 3, 0, 12, 40, 100, 0, 1225, 6860, 28812, 0, 1037232, 9779616, 69155856, 0, 7215143364, 114640611228, 1366133950467, 0, 410447355784752, 10995014015567296, 220899827040033856, 0, 190464942605452001344, 8604220484134405095680
```

## %E
```
%E a(17)-a(49) from <contributor name>, Dec 07 2026
```

## %o (PROG)
```
(Python)
from math import factorial as F
from fractions import Fraction as Q
def A(m):  # A005130
    r = Q(1)
    for i in range(m): r *= Q(F(3*i+1), F(m+i))
    return int(r)
def HT(k):  # half-turn symmetric ASMs, A005158 interleaved
    m, r = k//2, Q(1)
    for i in range(m): r *= Q(F(3*i)*F(3*i+2), F(m+i)**2)
    if k % 2: r *= Q(F(m)*F(3*m), F(2*m)**2)
    return int(r)
def a(n):
    if n % 4 == 2: return 0
    m = (n+1)//4  # n = 4m, 4m+1 or 4m-1
    return HT(2*m + (n - 4*m))*A(m)**2
```
(Checked: reproduces all of terms.txt, n = 1..49, including the 16 existing terms.)

## Comment for the editors
The new terms a(17)-a(49) were computed in two independent ways that agree on every term:
(A) the proven product formulas A_QT(4m) = A_HT(2m)*A(m)^2, A_QT(4m+-1) = A_HT(2m+-1)*A(m)^2, A_QT(4m+2) = 0 (Kuperberg; Razumov-Stroganov), in exact rational arithmetic, plus a brute-force enumeration confirming n = 1..7;
(B) a direct transfer-matrix count of quarter-turn-invariant height functions (concentric rings, frontier DP), using no product formula, in Python (n <= 33) and C++ with exact multi-precision counts (n <= 49).
Both reproduce all 16 existing terms. Only terms confirmed by both methods are submitted.


## Audit notes (adversarial review, 2 independent auditors; include the caveats below in the submission comment)

Verdicts: pass-with-caveats, pass-with-caveats

- Caveat: State that a(4k) for k <= 10 (n = 20, 24, 28, 32, 36, 40) already appear in A059476, and that a(n) = 0 for n == 2 (mod 4) is a known theorem. So the genuinely new nonzero values are a(n) for n = 17, 19, 21, 23, 25, 27, 29, 31, 33, 35, 37, 39, 41, 43, 44, 45, 47, 48, 49. Replace or annotate '%F Robbins gives a simple (conjectured) formula' to say the formulas are proven. Add %H links: A. V. Razumov and Yu. G. Stroganov, Enumeration of quarter-turn symmetric alternating-sign matrices of odd order, Theor. Math. Phys. 149 (2006) 1639-1650, arXiv:math-ph/0507003. Also Razumov-Stroganov, Enumerations of half-turn symmetric alternating-sign matrices of odd order, Theor. Math. Phys. 148 (2006), arXiv:math-ph/0504022. Kuperberg's Ann. Math. 156 (2002) 835-866 covers the even case. Add a %F line: a(4m) = A059475(m)*A005130(m)^2, a(4m+-1) = A005158(2m+-1)*A005130(m)^2, a(4m+2) = 0. Because the terms follow from proven closed forms, phrase the %E credit as 'a(17)-a(49) computed from the proven product formulas and checked by direct transfer-matrix count'. Do not present them as a computational discovery.
- Caveat: Terms a(20), a(24), a(28), a(32), a(36), a(40) were already in A059476 (a(4n)); the truly new values are the other n in 17..49. All terms follow from the proven product formulas (Kuperberg; Razumov-Stroganov) and were cross-checked by an independent formula-free transfer-matrix count over quarter-turn-symmetric height functions. Adjust the %E wording accordingly (e.g. 'a(17)-a(49) from ...' is acceptable only if the comment notes the A059476 overlap).
- Prior literature: OEIS A059476 (N. J. A. Sloane, 2001) already gives A005160(4n) for n <= 10, which overlaps the new terms at n = 20, 24, 28, 32, 36, 40. It is computed as A059475(n)*A005130(n)^2. I found no paper or table on the web listing the odd-order or n = 44, 48 values: searching for '69155856' and '7215143364' found nothing. Closed forms that imply all terms: Kuperberg, 'Symmetry classes of alternating-sign matrices under one roof', Ann. Math. 156 (2002) 835-866, arXiv:math/0008184, for the even case. Razumov and Stroganov, Theor. Math. Phys. 149 (2006) 1639-1650, arXiv:math-ph/0507003 (https://arxiv.org/abs/math-ph/0507003), for odd order. Razumov and Stroganov, arXiv:math-ph/0504022, for odd half-turn. Aval and Duchon, Electron. J. Combin. 17 (2010) R51, arXiv:0906.3445 and 0910.3047, for the even and quasi-invariant cases and the nonexistence at 4N+2.
- Prior literature: OEIS A059476 (Number of 4n X 4n quarter-turn symmetric ASMs, offset 0, oeisdata mirror revision of Dec 7 2026) contains 1, 2, 40, 6860, 9779616, 114640611228, 10995014015567296, 8604220484134405095680, 54849585336544518476372715520, 2845241019832977820277705514596768000, 1200139922362764777157943140382976769515000000, which equal A005160 at n=0,4,...,40. All match the claimed values. The formulas that generate every term: G. Kuperberg, 'Symmetry classes of alternating-sign matrices under one roof', Ann. Math. 156 (2002), arXiv:math/0008184 (even n), and A. V. Razumov and Yu. G. Stroganov, 'Enumeration of quarter-turn symmetric alternating-sign matrices of odd order', Theor. Math. Phys. 149 (2006), arXiv:math/0507003 (odd n). A git grep of the mirror finds no OEIS entry or b-file holding the non-4n terms (7215143364, 1366133950467, 410447355784752, ...). 69155856 appears in unrelated entries, which is a numeric coincidence.
