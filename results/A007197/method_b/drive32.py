#!/usr/bin/env python3
"""32-bit-storage variant (halves memory).  Usage:
   drive32.py L run <i>     -> runs cyl32 for modulus #i, writes raw_L{L}_m{i}.txt
   drive32.py L combine     -> CRT over all 4 moduli, prints 'n a(n)' for n=1..L-1
Env W=32 (default): moduli 2^32 + 3 primes < 2^32; W=16: 2^16 + 7 primes < 2^16 (product ~2^128)."""
import subprocess, sys
L = int(sys.argv[1]); C = L; K = L + 4
import os
W = int(os.environ.get("W", "32"))
if W == 32:
    QS = [0, 4294967291, 4294967279, 4294967231]; EXE = "./cyl32"
else:  # W=16
    QS = [0, 65521, 65519, 65497, 65479, 65449, 65447, 65437]; EXE = "./cyl16"
MS = [1 << W] + QS[1:]
def isprime(q): return q > 1 and all(q % d for d in range(2, int(q**0.5) + 1))
assert all(isprime(q) for q in QS[1:])

def X_of(num, den, M):
    assert den[0] % M == 1 and num[0] % M == 1
    lam = [0] * C
    for n in range(C):
        lam[n] = (num[n] - sum(den[i] * lam[n - i] for i in range(1, n + 1))) % M
    X = [0] * C
    for n in range(1, C):
        X[n] = (n * lam[n] - sum(lam[i] * X[n - i] for i in range(1, n))) % M
    return X

if sys.argv[2] == "run":
    i = int(sys.argv[3])
    out = subprocess.run(["nice", "-n", "19", EXE, str(L), str(C), str(K), str(QS[i])],
                         capture_output=True, text=True, check=True).stdout
    open(f"raw{W}_L{L}_m{i}.txt", "w").write(out)
else:
    res = {}
    allX = []
    for i, M in enumerate(MS):
        rows = {}
        for line in open(f"raw{W}_L{L}_m{i}.txt"):
            t = line.split(); rows[int(t[1])] = [int(x) % M for x in t[2:]]
        allX.append({k: X_of(rows[k], rows[k - 1], M) for k in (K - 1, K)})
    Mt = 1
    for M in MS: Mt *= M
    for k in (K - 1, K):
        vals = []
        for n in range(1, C):
            x = 0
            for i, M in enumerate(MS):
                Mi = Mt // M
                x += allX[i][k][n] * Mi * pow(Mi, -1, M)
            x %= Mt
            if x > Mt // 2: x -= Mt
            assert abs(x) < Mt >> 8 and x % L == 0, (n, x)
            vals.append((-1) ** (n + 1) * (x // L))
        res[k] = vals
    assert res[K] == res[K - 1], "power iteration not converged"
    for n, v in enumerate(res[K], 1): print(n, v)
