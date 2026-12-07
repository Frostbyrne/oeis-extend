# Combine helix3 outputs mod 2^64 and mod 2^61-1 into signed integers (|a| < 2^124).
import sys
P = 2**61 - 1; Q = 2**64; N = P * Q
A = [l.split() for l in open(sys.argv[1])]; B = [l.split() for l in open(sys.argv[2])]
for a, b in zip(A, B):
    assert a[0] == b[0] and a[2] == b[2] == 'stable', (a, b)
    x, y = int(a[1]), int(b[1])  # x mod 2^64, y mod P
    v = (x + Q * ((y - x) * pow(Q, -1, P) % P)) % N
    if v > N // 2: v -= N
    print(a[0], v)
