#!/usr/bin/env python3
"""A005160 method B (fast variant): same height-function / concentric-ring model as ring.py,
but each ring-to-ring transfer is done cell by cell (frontier DP) so cost is
O(#states * ring length) instead of O(#(old,new) pairs).
Mixed state during transfer k->k+1 after placing t new cells:
   (q'_0..q'_{t-1}) + (q_{t+1}..q_{s-2})      (q_0 is never needed; q_{s-1} is checked at t=0)."""
import sys
from collections import defaultdict

def count(n, verbose=False):
    if n == 0: return 1
    states = {tuple(range(n)): 1}
    k = 0; peak = 0
    while True:
        s = n - 2*k
        if s == 1:
            return sum(states.values()), peak
        if s == 2:
            c = n//2
            if (c - n) % 2: return 0, peak
            return sum(v for q, v in states.items() if abs(q[1]-c) == 1), peak
        L = s - 2
        # t = 0: choose q'_0 in q[1]+-1 with |q[s-1] - (n - q'_0)| = 1 ; state -> (q'_0,) + q[2..s-2]
        cur = defaultdict(int)
        for q, v in states.items():
            for x in (q[1]-1, q[1]+1):
                if abs(q[s-1] - (n - x)) == 1:
                    cur[(x,) + q[2:s-1]] += v
        for t in range(1, L):
            nxt = defaultdict(int)
            # state layout: new[0..t-1] + old[t+1..s-2]; old[t+1] is at index t
            for st, v in cur.items():
                prev = st[t-1]; base = st[t]
                for x in (base-1, base+1):
                    if abs(x - prev) == 1:
                        nxt[st[:t] + (x,) + st[t+1:]] += v
            cur = nxt
            peak = max(peak, len(cur))
        states = defaultdict(int)
        for st, v in cur.items():
            if abs(st[-1] - (n - st[0])) == 1:
                states[st] += v
        peak = max(peak, len(states))
        k += 1

if __name__ == '__main__':
    lo, hi = int(sys.argv[1]), int(sys.argv[2])
    for n in range(lo, hi+1):
        a, p = count(n)
        print(n, a, flush=True)
        print("# n=%d peak_states=%d" % (n, p), file=sys.stderr, flush=True)
