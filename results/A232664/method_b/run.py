import subprocess, sys, time
P=[(1<<61)-1,(1<<62)-57,(1<<62)-87]
def isprime(q):
    if q<2: return False
    for a in [2,3,5,7,11,13,17,19,23,29,31,37]:
        if q%a==0: return q==a
    d=q-1;s=0
    while d%2==0: d//=2;s+=1
    for a in [2,3,5,7,11,13,17,19,23,29,31,37]:
        x=pow(a,d,q)
        if x in(1,q-1): continue
        for _ in range(s-1):
            x=x*x%q
            if x==q-1: break
        else: return False
    return True
assert all(isprime(q) for q in P)
def crt(rs,ms):
    x,M=0,1
    for r,m in zip(rs,ms):
        t=((r-x)*pow(M,-1,m))%m; x+=M*t; M*=m
    return x,M
known=[1,1,2,4,16,56,408,2376,19920,156096,1711680,16851072,216434304,2557907712,38102969088]
lo,hi=int(sys.argv[1]),int(sys.argv[2])
for n in range(lo,hi+1):
    if n==1: val=1; print(n,val,flush=True); continue
    t=time.time()
    rs=[int(subprocess.check_output(['nice','-n','19','./suffixdp',str(n),str(q)])) for q in P]
    x2,M2=crt(rs[:2],P[:2]); x3,M3=crt(rs,P)
    import math
    assert x2==x3 and x2<=math.factorial(n-1), (n,x2,x3)   # third prime consistency check
    ok = '' if n>len(known) else (' KNOWN-OK' if x2==known[n-1] else ' MISMATCH')
    print(n,x2,'%.1fs'%(time.time()-t),ok,flush=True)
