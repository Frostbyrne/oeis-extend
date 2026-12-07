# Brute force: enumerate all n x n ASMs row by row (partial column sums in {0,1},
# each row's nonzero entries alternate +1,-1,...,+1) and test A == rot180(A).
import sys
from itertools import product
def rows(n):
    out = []
    for r in product((-1, 0, 1), repeat=n):
        s = 0; ok = True
        for x in r:
            s += x
            if s < 0 or s > 1: ok = False; break
        if ok and s == 1: out.append(r)
    return out
def count(n):
    R = rows(n); tot = 0
    def rec(i, col, M):
        nonlocal tot
        if i == n:
            if all(c == 1 for c in col) and all(M[a][b] == M[n-1-a][n-1-b] for a in range(n) for b in range(n)):
                tot += 1
            return
        for r in R:
            nc = [c + x for c, x in zip(col, r)]
            if all(0 <= c <= 1 for c in nc):
                M.append(r); rec(i + 1, nc, M); M.pop()
    rec(0, [0]*n, [])
    return tot
for n in range(1, int(sys.argv[1]) + 1):
    print(n, count(n), flush=True)
