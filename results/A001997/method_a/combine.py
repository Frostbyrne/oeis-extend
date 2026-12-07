# a(n) = (T(n) + F(n)) / 16 for n>=1 (Burnside over D4 x reversal), a(0)=1.
# T.txt: "n T(n)" from trails2; F.txt: "n F(n)" from fixpts. Checks against OEIS data, writes terms.txt.
import re
T={int(a):int(b) for a,b in (l.split() for l in open('T.txt'))}
F={int(a):int(b) for a,b in (l.split() for l in open('F.txt'))}
txt=open('data/entries/A001997.seq').read()
known=[int(x) for x in ''.join(re.findall(r'%[STU] A001997 (.*)',txt)).replace(' ','').split(',') if x]
out={0:1}
for n in sorted(T):
    if n==0: continue
    s=T[n]+F[n]; assert s%16==0,(n,s); out[n]=s//16
ok=all(out[i]==v for i,v in enumerate(known)); print('known terms 0..%d reproduced:'%(len(known)-1),ok)
for i,v in enumerate(known):
    if out[i]!=v: print('MISMATCH',i,out[i],v)
with open('terms.txt','w') as f:
    for n in sorted(out): f.write(f"{n} {out[n]}\n")
for n in sorted(out):
    if n>=len(known): print('new',n,out[n])
