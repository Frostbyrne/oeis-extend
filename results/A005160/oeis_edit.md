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
