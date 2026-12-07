# Robbins' conjectured product formula for half-turn symmetric ASMs, proven by
# Kuperberg (even n, 2002) and Razumov-Stroganov (odd n, 2005/06):
#   A_HT(2k)   = A_HT(2k-1) * (4/3) * C(3k,k)/C(2k,k)
#   A_HT(2k+1) = A_HT(2k)   *         C(3k,k)/C(2k,k)
from fractions import Fraction
from math import comb
import sys
N = int(sys.argv[1]) if len(sys.argv) > 1 else 27
a = Fraction(1)
for n in range(1, N + 1):
    if n > 1:
        k = n // 2
        a *= Fraction(comb(3*k, k), comb(2*k, k)) * (Fraction(4, 3) if n % 2 == 0 else 1)
    assert a.denominator == 1
    print(n, a.numerator)
