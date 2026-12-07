#!/usr/bin/env python3
"""Driver: run cyl64 (mod 2^64) and cylp (mod 2^61-1) for circumference L,
form Lambda_L = v_K[0]/v_{K-1}[0], X = z Lambda'/Lambda, CRT, then
a(n) = (-1)^(n+1) X_n / L for n = 1..L-1.  Checks convergence in K."""
import subprocess, sys
L = int(sys.argv[1]); C = L  # coefficients z^0..z^(L-1)
K = int(sys.argv[2]) if len(sys.argv) > 2 else L + 4
M1, M2 = 1 << 64, (1 << 61) - 1

def run(exe, M):
    out = subprocess.run(["nice", "-n", "19", exe, str(L), str(C), str(K)],
                         capture_output=True, text=True, check=True).stdout
    rows = {}
    for line in out.split("\n"):
        if line.startswith("k "):
            t = line.split(); rows[int(t[1])] = [int(x) % M for x in t[2:]]
    return rows

def X_of(num, den, M):
    # Lambda = num/den mod (M, z^C); den[0] = 1
    assert den[0] % M == 1 and num[0] % M == 1
    lam = [0] * C
    for n in range(C):
        s = num[n] - sum(den[i] * lam[n - i] for i in range(1, n + 1))
        lam[n] = s % M
    # X = z lam'/lam : X_n = n lam_n - sum_{i=1}^{n-1} lam_i X_{n-i}... (lam0=1)
    X = [0] * C
    for n in range(1, C):
        X[n] = (n * lam[n] - sum(lam[i] * X[n - i] for i in range(1, n))) % M
    return X

r1 = run("./cyl64", M1); r2 = run("./cylp", M2)
res = {}
for k in (K - 1, K):
    X1 = X_of(r1[k], r1[k - 1], M1); X2 = X_of(r2[k], r2[k - 1], M2)
    vals = []
    for n in range(1, C):
        # CRT
        x = (X1[n] + M1 * (((X2[n] - X1[n]) * pow(M1, -1, M2)) % M2)) % (M1 * M2)
        if x > M1 * M2 // 2: x -= M1 * M2
        assert x % L == 0, (n, x)
        assert abs(x) < (M1 * M2) >> 8
        vals.append((-1) ** (n + 1) * (x // L))
    res[k] = vals
assert res[K] == res[K - 1], "power iteration not converged"
for n, v in enumerate(res[K], 1):
    print(n, v)
