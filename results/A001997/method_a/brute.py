# Independent check: enumerate all trails of length n, canonicalize under D4 x reversal x translation, count orbits.
import sys
D=[(1,0),(0,1),(-1,0),(0,-1)]
def trails(n):
    out=[]
    def rec(p,used,path):
        if len(path)==n: out.append(tuple(path)); return
        for k,(dx,dy) in enumerate(D):
            q=(p[0]+dx,p[1]+dy); e=frozenset((p,q))
            if e in used: continue
            used.add(e); path.append(k); rec(q,used,path); path.pop(); used.remove(e)
    rec((0,0),set(),[]); return out
mats=[]
for m in range(8):
    def f(k,m=m):
        kk=k if m<4 else (4-k)%4
        return (kk+m%4)%4
    mats.append(f)
def canon(w):
    best=None
    for f in mats:
        a=tuple(f(k) for k in w); b=tuple(f((k+2)%4) for k in reversed(w))
        for c in (a,b):
            if best is None or c<best: best=c
    return best
for n in range(0,int(sys.argv[1])+1):
    print(n, len({canon(w) for w in trails(n)}))
