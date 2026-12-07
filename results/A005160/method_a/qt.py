#!/usr/bin/env python3
"""A005160: number of n X n ASMs invariant under a quarter turn.
Proven formulas (Kuperberg 2002 even; Razumov-Stroganov 2005 odd):
  A_QT(4m)   = A_HT(2m)   * A(m)^2
  A_QT(4m+1) = A_HT(2m+1) * A(m)^2
  A_QT(4m-1) = A_HT(2m-1) * A(m)^2
  A_QT(4m+2) = 0
A(m) = prod_{i<m} (3i+1)!/(m+i)!   (A005130)
A_HT(2m) = prod_{i<m} (3i)!(3i+2)!/((m+i)!)^2
A_HT(2m+1) = A_HT(2m) * m!(3m)!/((2m)!)^2
"""
import sys
from math import factorial as F
from fractions import Fraction

def A(m):
    r = Fraction(1)
    for i in range(m): r *= Fraction(F(3*i+1), F(m+i))
    assert r.denominator == 1; return r.numerator

def HT(k):
    m = k // 2
    r = Fraction(1)
    for i in range(m): r *= Fraction(F(3*i)*F(3*i+2), F(m+i)**2)
    if k % 2: r *= Fraction(F(m)*F(3*m), F(2*m)**2)
    assert r.denominator == 1; return r.numerator

def QT(n):
    r = n % 4
    if r == 2: return 0
    if r == 0: m = n//4; return HT(2*m)*A(m)**2
    if r == 1: m = n//4; return HT(2*m+1)*A(m)**2
    m = (n+1)//4; return HT(2*m-1)*A(m)**2

N = int(sys.argv[1]) if len(sys.argv) > 1 else 40
known = [1,0,1,2,3,0,12,40,100,0,1225,6860,28812,0,1037232,9779616]
for i, v in enumerate(known, 1): assert QT(i) == v, (i, QT(i), v)
print("all 16 known terms reproduced", file=sys.stderr)
for n in range(1, N+1): print(n, QT(n))
