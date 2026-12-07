/* A002844: classes of binary trees with n leaves under the medial congruence
   (AB)(CD) ~ (AC)(BD).  Class-pair recursion with union-find.
   A class at level n is a pair (cx,cy) of classes (levels i, n-i) modulo the root
   medial move: (cx,cy) ~ (cls(A,C), cls(B,D)) for every product decomposition
   A*B in cx, C*D in cy.  Decompositions of a class = all pairs mapped to it.  */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
#define MAXN 24
typedef uint32_t u32; typedef uint64_t u64;
static u64 a[MAXN+1], P[MAXN+1], base[MAXN+1][MAXN+1];
static u32 *cls[MAXN+1];          /* pair index -> class id */
static u64 *decstart[MAXN+1];     /* class -> start in declist */
static u64 *declist[MAXN+1];      /* packed (sz<<58)|(ia<<29)|ib */
static u32 *par;
static u32 find(u32 x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
static inline u64 pidx(int m,int i,u64 ia,u64 ib){ return base[m][i]+ia*a[m-i]+ib; }
int main(int argc,char**argv){
  int N=atoi(argv[1]);
  a[1]=1;
  for(int n=2;n<=N;n++){
    clock_t t0=clock();
    u64 p=0; for(int i=1;i<n;i++){ base[n][i]=p; p+=a[i]*a[n-i]; } P[n]=p;
    if(p>=0xffffffffULL){fprintf(stderr,"too big\n");return 1;}
    par=malloc(p*sizeof(u32)); for(u64 k=0;k<p;k++) par[k]=(u32)k;
    for(int i=2;i<=n-2;i++){ int j=n-i;
      for(u64 cx=0;cx<a[i];cx++){
        for(u64 s=decstart[i][cx];s<decstart[i][cx+1];s++){
          u64 dx=declist[i][s]; int sa=dx>>58; u64 A=(dx>>29)&0x1fffffff, B=dx&0x1fffffff; int sb=i-sa;
          for(u64 cy=0;cy<a[j];cy++){
            u32 r0=find((u32)pidx(n,i,cx,cy));
            for(u64 t=decstart[j][cy];t<decstart[j][cy+1];t++){
              u64 dy=declist[j][t]; int sc=dy>>58; u64 C=(dy>>29)&0x1fffffff, D=dy&0x1fffffff; int sd=j-sc;
              u32 ac=cls[sa+sc][pidx(sa+sc,sa,A,C)], bd=cls[sb+sd][pidx(sb+sd,sb,B,D)];
              u32 r1=find((u32)pidx(n,sa+sc,ac,bd));
              if(r1!=r0){ if(r1<r0){par[r0]=r1;r0=r1;} else par[r1]=r0; }
            }
          }
        }
      }
    }
    if(n==N){ /* final level: only count roots, store nothing */
      u64 nc=0; for(u64 k=0;k<p;k++) if(par[k]==k) nc++;
      free(par); a[n]=nc;
      printf("%d %llu\n",n,(unsigned long long)nc); fflush(stdout);
      fprintf(stderr,"n=%d pairs=%llu classes=%llu time=%.1fs\n",n,(unsigned long long)p,(unsigned long long)nc,(double)(clock()-t0)/CLOCKS_PER_SEC);
      break;
    }
    /* relabel */
    u32 *c=malloc(p*sizeof(u32)); u64 nc=0;
    for(u64 k=0;k<p;k++){ u32 r=find((u32)k); if(r==k) c[k]=(u32)nc++; else c[k]=c[r]; } /* r<k always */
    free(par);
    a[n]=nc; cls[n]=c;
    if(n==N-1){ /* cls/decs of level N-1 are never used at level N */
      free(c); cls[n]=NULL;
      printf("%d %llu\n",n,(unsigned long long)nc); fflush(stdout);
      fprintf(stderr,"n=%d pairs=%llu classes=%llu time=%.1fs\n",n,(unsigned long long)p,(unsigned long long)nc,(double)(clock()-t0)/CLOCKS_PER_SEC);
      continue;
    }
    decstart[n]=calloc(nc+1,sizeof(u64)); declist[n]=malloc(p*sizeof(u64));
    for(u64 k=0;k<p;k++) decstart[n][c[k]+1]++;
    for(u64 k=0;k<nc;k++) decstart[n][k+1]+=decstart[n][k];
    u64 *fill=malloc(nc*sizeof(u64)); for(u64 k=0;k<nc;k++) fill[k]=decstart[n][k];
    for(int i=1;i<n;i++) for(u64 ia=0;ia<a[i];ia++) for(u64 ib=0;ib<a[n-i];ib++){
      u64 k=pidx(n,i,ia,ib); declist[n][fill[c[k]]++]=((u64)i<<58)|(ia<<29)|ib; }
    free(fill);
    printf("%d %llu\n",n,(unsigned long long)nc); fflush(stdout);
    fprintf(stderr,"n=%d pairs=%llu classes=%llu time=%.1fs\n",n,(unsigned long long)p,(unsigned long long)nc,(double)(clock()-t0)/CLOCKS_PER_SEC);
  }
  return 0;
}
