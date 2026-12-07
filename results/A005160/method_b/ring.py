#!/usr/bin/env python3
"""A005160 method B: count quarter-turn-invariant ASMs directly via height functions.
Height function h on (n+1)x(n+1) grid points, boundary h(i,0)=i,h(0,j)=j,h(n,j)=n-j,h(i,n)=n-i,
neighbours differ by +-1.  Quarter-turn invariance of the ASM <=> h(j,n-i) = n - h(i,j).
Transfer matrix over concentric square rings; a ring state is the height on one quarter of the ring."""
import sys
from collections import defaultdict

def count(n):
    if n == 0: return 1
    states = {tuple(range(n)): 1}          # ring 0 quarter: (0,0..n-1) -> h = j
    k = 0
    while True:
        s = n - 2*k
        if s == 1:   # innermost single point ring, closure already enforced
            return sum(states.values())
        if s == 2:   # inner is centre point, value n/2
            if n % 2: raise Exception
            c = n//2
            if (c - n) % 2: return 0       # centre must satisfy h = n-h with right parity
            return sum(v for q, v in states.items() if abs(q[1]-c) == 1)
        L = s - 2
        new = defaultdict(int)
        for q, v in states.items():
            # DFS over q' of length L
            out = []
            def rec(t, cur):
                if t == L:
                    if abs(cur[-1] - (n - cur[0])) == 1:
                        out.append(tuple(cur))
                    return
                base = q[t+1]
                for x in (base-1, base+1):
                    if t == 0:
                        if abs(q[s-1] - (n - x)) != 1: continue
                    elif abs(x - cur[-1]) != 1: continue
                    cur.append(x); rec(t+1, cur); cur.pop()
            rec(0, [])
            for qq in out: new[qq] += v
        states = new
        k += 1

if __name__ == '__main__':
    lo, hi = int(sys.argv[1]), int(sys.argv[2])
    for n in range(lo, hi+1):
        print(n, count(n), flush=True)
