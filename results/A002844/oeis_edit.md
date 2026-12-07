# OEIS edit for A002844

%S/T/U (DATA), new terms appended:
```
1, 1, 2, 5, 13, 36, 102, 296, 871, 2599, 7830, 23799, 72855, 224455, 695303, 2164491, 6767492, 21242801, 66917825, 211486582
```
(124 characters. It fits in the data field, so no b-file is needed.)

%E line:
```
a(17)-a(20) from <contributor name>, Dec 07 2026
```

PROG (method B, brute force, 46 lines of C; it is the shorter of the two programs). Usage: `./brute N [S]` prints n a(n) for n = S..N. It needs C(n-1) 32-bit words of RAM, so it is limited to n <= 20.
```
(C)
/* A002844 method B: explicit brute force over all binary trees with n leaves.
   Every tree gets its Catalan rank. For every tree and every internal node of the
   form (A B)(C D) we compute the rank of the tree with that node rewritten to
   (A C)(B D) and union the two ranks in a union-find array of size C(n).
   a(n) = number of union-find roots. No congruence/class reasoning is used. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64; typedef uint32_t u32;
static u64 C[32], OFF[32][32];
static u32 *P;
typedef struct { int sz, l, r; u64 rank, mult; } Node;
static Node nd[64]; static int nn;
static int unrank(int n, u64 r, u64 mult){
  int id = nn++; nd[id].sz=n; nd[id].rank=r; nd[id].mult=mult; nd[id].l=nd[id].r=-1;
  if(n==1) return id;
  int i=1; while(i<n-1 && r>=OFF[n][i+1]) i++;
  u64 rr=r-OFF[n][i]; u64 rl=rr/C[n-i], rR=rr%C[n-i];
  int a=unrank(i,rl,mult*C[n-i]); int b=unrank(n-i,rR,mult);
  nd[id].l=a; nd[id].r=b; return id;
}
static inline u64 rk(int i,u64 rl,int j,u64 rr){ return OFF[i+j][i]+rl*C[j]+rr; }
static inline u32 find(u32 x){ while(P[x]!=x){ P[x]=P[P[x]]; x=P[x]; } return x; }
static inline void unite(u32 a,u32 b){ a=find(a); b=find(b); if(a==b) return; if(a<b) P[b]=a; else P[a]=b; }
int main(int argc,char**argv){
  int N=atoi(argv[1]); int S=argc>2?atoi(argv[2]):1;
  C[1]=1; for(int n=2;n<32;n++){ C[n]=0; for(int i=1;i<n;i++){ OFF[n][i]=C[n]; C[n]+=C[i]*C[n-i]; } }
  for(int n=S;n<=N;n++){
    u64 T=C[n]; if(T>0xFFFFFFFFull){ fprintf(stderr,"too big\n"); return 1; }
    P=malloc(sizeof(u32)*T); for(u64 t=0;t<T;t++) P[t]=(u32)t;
    for(u64 t=0;t<T;t++){
      nn=0; unrank(n,t,1);
      for(int v=0;v<nn;v++){
        int L=nd[v].l, R=nd[v].r; if(L<0||nd[L].l<0||nd[R].l<0) continue;
        Node*A=&nd[nd[L].l],*B=&nd[nd[L].r],*Cc=&nd[nd[R].l],*D=&nd[nd[R].r];
        u64 ac=rk(A->sz,A->rank,Cc->sz,Cc->rank), bd=rk(B->sz,B->rank,D->sz,D->rank);
        u64 nr=rk(A->sz+Cc->sz,ac,B->sz+D->sz,bd);
        u64 t2=t+(nr-nd[v].rank)*nd[v].mult;  /* modular arithmetic handles negative delta */
        if(t2>t) unite((u32)t,(u32)t2);
      }
    }
    u64 cnt=0; for(u64 t=0;t<T;t++) if(P[t]==t) cnt++;
    printf("%d %llu\n",n,(unsigned long long)cnt); fflush(stdout); free(P);
  }
  return 0;
}
```
If the editors find 46 lines too long for %o, it can be attached as an a-file instead.

Comment for the editors:
```
a(17)-a(20) were computed by two independently written C programs that use exact integer arithmetic. Program A works on congruence classes recursively: a class with n leaves is a pair of smaller classes modulo the root medial move, and union-find counts the classes. Program B does a plain brute force over all C(n-1) binary trees with n leaves. It joins each tree with every tree reachable by one medial rewrite (AB)(CD) -> (AC)(BD) at any node and counts connected components. It uses no class reasoning. Both programs reproduce a(1)-a(16) and agree on a(17)-a(20). Program A also gives a(21) = 670368103, but no second program has checked it, so it is not submitted.


## Audit notes (adversarial review, 2 independent auditors; include the caveats below in the submission comment)

Verdicts: pass-with-caveats, pass-with-caveats

- Caveat: Replace the '<contributor name>' placeholder in the %E line. In the PROG comment, change 'union-find array of size C(n)' to 'size Catalan(n-1) (= C[n] in the code)'. If %o is too long, offer brute.c as an a-file. Keep a(21) = 670368103 out of the submission, because only one program has computed it.
- Caveat: Terms are indexed by number of leaves (as in the existing data; the %N wording 'nodes' means leaves). The medial move (AB)(CD)->(AC)(BD) is applied at any internal node (congruence closure); this interpretation reproduces all known a(1)-a(16). a(17)-a(20) were computed by direct brute force over all Catalan(n-1) trees and confirmed by an independent class-recursion program. No formula or conjecture is used. a(21)=670368103 is from one program only and is not submitted.
- Prior literature: None found beyond a(16). On 2026-12-07 the live OEIS entry A002844 (#48, Sep 29 2023) ends at a(16) = 2164491. Its b-file also ends at 16, and the revision history shows no pending draft. Foster, arXiv:1003.2081, Table 2 is cited in the entry for D(n), and the OEIS data already goes further than that table. The local oeisdata mirror is a sparse checkout with no sequence files, so I could not cross-search other sequences offline for 6767492 or 211486582.
- Prior literature: None found beyond n=16. Tyler Foster, arXiv:1003.2081 (2010), table on p.3, gives D(n) only for n<=7 (1,1,2,5,13,36,102). OEIS credits a(11)-a(14) to Zeilberger (2017) and a(15)-a(16) to Sean A. Irvine (2023). Lehtonen and Waldhauser, arXiv:2310.09184, discuss medial quasigroups and equivalence relations on binary trees but give no counts for this sequence. Web searches for 6767492, 21242801 and 211486582 with medial/bracketing/tree context found nothing. In the local oeisdata mirror (HEAD b5f459a, Dec 7 2026), the run 2164491,6767492 appears in no sequence, and A002844 is still at #48 with 16 terms. A279196 (Guy's sequence D) is related but different (it diverges at a(8)=295).
