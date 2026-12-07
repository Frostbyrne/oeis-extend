#!/usr/bin/env python3
"""Run htsasm DP for n=1..NMAX, CRT-combine (mod 2^128 * (2^61-1)), compare with
Robbins/Hasler formula and OEIS data. Usage: run.py NMAX"""
import sys, subprocess, time
from math import comb
P = 2**61 - 1; M2 = 2**128
known = [1,2,3,10,25,140,588,5544,39204,622908,7422987,198846076]
def formula(N):
    a = {1: 1}
    for n in range(2, N+1):
        k = n//2
        num = a[n-1] * comb(3*k, k) * (4 if n % 2 == 0 else 3)
        den = comb(2*k, k) * 3
        assert num % den == 0
        a[n] = num // den
    return a
NMAX = int(sys.argv[1]); F = formula(NMAX)
out = open('terms.txt', 'w')
for n in range(1, NMAX+1):
    t = time.time()
    r = subprocess.run(['nice', '-n', '19', './htsasm', str(n)], capture_output=True, text=True, check=True).stdout.split()
    lo, mp = int(r[1]), int(r[2])
    x = (lo + M2 * (((mp - lo) * pow(M2, -1, P)) % P))  # CRT, value mod 2^128*P
    assert x < M2 * P // 2, "value too close to modulus"
    ok_f = (x == F[n]); ok_k = (n > len(known)) or (x == known[n-1])
    print(n, x, 'formula_ok' if ok_f else 'FORMULA_MISMATCH', 'known_ok' if ok_k else 'KNOWN_MISMATCH', f'{time.time()-t:.1f}s', flush=True)
    assert ok_k
    out.write(f'{n} {x}\n'); out.flush()
