#!/usr/bin/env python3
"""Usage: run.py s  -> runs ./flm with 5 primes (~2^62), CRT on 4, checks with 5th, prints a(n)."""
import sys, subprocess, random
def isprime(n):
    if n<2: return False
    for p in [2,3,5,7,11,13,17,19,23,29,31,37]:
        if n%p==0: return n==p
    d=n-1;r=0
    while d%2==0: d//=2;r+=1
    for a in [2,3,5,7,11,13,17,19,23,29,31,37]:
        x=pow(a,d,n)
        if x in (1,n-1): continue
        for _ in range(r-1):
            x=x*x%n
            if x==n-1: break
        else: return False
    return True
primes=[]; c=(1<<62)-1
while len(primes)<5:
    c-=2
    if isprime(c): primes.append(c)
s=int(sys.argv[1])
res=[]
for p in primes:
    out=subprocess.run(["nice","-n","19","./flm",str(s),str(p)],capture_output=True,text=True,check=True).stdout
    res.append({int(a):int(b) for a,b in (l.split() for l in out.split("\n") if l)})
def crt(rs,ps):
    M=1;x=0
    for r,p in zip(rs,ps):
        t=((r-x)*pow(M,-1,p))%p; x+=M*t; M*=p
    return x if x<=M//2 else x-M
for n in sorted(res[0]):
    v3=crt([res[i][n] for i in range(4)],primes[:4])
    v4=crt([res[i][n] for i in range(5)],primes)
    assert v3==v4, n
    print(n,(-1)**(n+1)*v3)
