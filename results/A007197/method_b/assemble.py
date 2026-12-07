import os
known=[1,5,31,209,1476,10739,79780,601905,4595485,35419710,275109858,2150537435,16901814190,133452123796,1057920031536]
res={}
for L in range(15,40):
    for f in (f'out/L{L}.txt', f'out/L{L}.crt.txt'):
        if os.path.exists(f):
            rows=[l.split() for l in open(f)]
            assert all(len(r)<3 or r[2]=='stable' for r in rows), f
            res[L]={int(r[0]):int(r[1]) for r in rows}
Ls=sorted(res)
for L in Ls:
    assert all(res[L][n]==known[n-1] for n in range(1,16)), L
    if L+1 in res: assert all(res[L][n]==res[L+1][n] for n in range(1,L+1)), L
Lmax=Ls[-1]
print("widths",Ls[0],"..",Lmax,"all consistent; known terms reproduced")
with open('terms.txt','w') as f:
    for n in range(1,Lmax+1): f.write(f"{n} {res[Lmax][n]}\n")
