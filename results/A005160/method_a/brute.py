#!/usr/bin/env python3
"""Independent brute-force check: enumerate all n X n ASMs row by row
(column partial sums in {0,1}), count those equal to their 90-degree rotation."""
import sys
def asms(n):
    rows=[]
    def rowgen(colsum):  # colsum[j] in {0,1}; row entries in {-1,0,1}, row alternates starting +1
        out=[]
        def rec(j,row,s):
            if j==n:
                if s==1: out.append(tuple(row))
                return
            for v in (0,1,-1):
                ns=s+v; c=colsum[j]+v
                if ns<0 or ns>1 or c<0 or c>1: continue
                row.append(v); rec(j+1,row,ns); row.pop()
        rec(0,[],0); return out
    def rec(i,colsum,M):
        if i==n:
            if all(c==1 for c in colsum): yield M
            return
        for r in rowgen(colsum):
            yield from rec(i+1,tuple(c+v for c,v in zip(colsum,r)),M+[r])
    yield from rec(0,tuple([0]*n),[])
def rot(M):
    n=len(M); return [tuple(M[n-1-j][i] for j in range(n)) for i in range(n)]
for n in range(1,int(sys.argv[1])+1):
    print(n, sum(1 for M in asms(n) if rot(M)==[tuple(r) for r in M]))
