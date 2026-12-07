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
