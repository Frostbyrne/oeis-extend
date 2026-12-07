/* Cylinder (periodic strip) transfer matrix for the hard-square lattice gas.
 * Circumference L, activity z per occupied site, series truncated mod z^C.
 * Row-to-row transfer T is applied site by site; the dominant eigenvalue
 * Lambda_L(z) is obtained by power iteration: we print v_k[empty] for each
 * full row k (series coefficients mod M), with M = 2^64 (default) or
 * M = 2^61-1 (-DMODP).  The driver forms Lambda = v_k[0]/v_{k-1}[0].
 *
 * Intermediate state after j sites of the new row:
 *   prefix c_0..c_{j-1} (linear no-adjacent string), suffix b_j..b_{L-1}
 *   (linear no-adjacent string).  index = ip*S + is.
 *   prefix order: recursive on LAST bit (p'0 block first, then p''01).
 *   suffix order: recursive on FIRST bit (0s' block first, then 10s'').
 * The cyclic constraint c_{L-1}&c_0 = 0 is applied as a filter at row end.
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef uint64_t u64;
#if defined(W16)
#define W32
typedef uint16_t E;  /* element storage; modulus 2^16 (Q=0) or prime Q */
static uint32_t Q;
static inline E ADD(E a,E b){ if(!Q) return (E)(a+b); uint32_t s=(uint32_t)a+b; return s>=Q? (E)(s-Q):(E)s;}
#elif defined(W32)
typedef uint32_t E;  /* element storage; modulus 2^32 (Q=0) or prime Q */
static uint32_t Q;
static inline E ADD(E a,E b){ if(!Q) return a+b; uint64_t s=(uint64_t)a+b; return s>=Q? (E)(s-Q):(E)s;}
#elif defined(MODP)
static const u64 PM = (1ULL<<61)-1;
static inline u64 ADD(u64 a,u64 b){u64 s=a+b; return s>=PM? s-PM : s;}
#else
static inline u64 ADD(u64 a,u64 b){return a+b;}
#endif
#ifndef W32
typedef u64 E;
#endif

static u64 F[100]; /* Fibonacci F[1]=F[2]=1 */

int main(int argc,char**argv){
  int L=atoi(argv[1]); int C=atoi(argv[2]); int K=atoi(argv[3]);
#ifdef W32
  Q=(uint32_t)strtoul(argv[4],0,10);
#endif
  F[0]=0;F[1]=1; for(int i=2;i<100;i++)F[i]=F[i-1]+F[i-2];
  /* max states over steps */
  u64 maxst=0; for(int j=0;j<=L;j++){u64 s=F[j+2]*F[L-j+2]; if(s>maxst)maxst=s;}
  fprintf(stderr,"L=%d C=%d K=%d maxstates=%llu mem=%.2f GB\n",L,C,K,(unsigned long long)maxst,2.0*maxst*C*sizeof(E)/1e9);
  E *A=malloc(maxst*C*sizeof(E)), *B=malloc(maxst*C*sizeof(E));
  if(!A||!B){fprintf(stderr,"alloc fail\n");return 1;}
  /* masks of length-L strings in prefix order */
  u64 NL=F[L+2];
  u64 **mk=malloc((L+1)*sizeof(u64*));
  for(int j=0;j<=L;j++){
    mk[j]=malloc(F[j+2]*8);
    if(j==0){mk[0][0]=0;continue;}
    u64 n0=F[j+1];
    for(u64 i=0;i<n0;i++) mk[j][i]=mk[j-1][i];               /* p'0 */
    if(j==1){mk[1][1]=1ULL;}
    else for(u64 i=0;i<F[j];i++) mk[j][n0+i]=mk[j-2][i]|(1ULL<<(j-1)); /* p''01 */
    if(j>=2 && j<L-1 && j!=L-2){ } /* keep all; freed below */
  }
  /* rank in prefix order of a mask of length j */
  /* idx_p(p) : if last bit 0 -> idx_p(p'), else F[j+1]+idx_p(p'') */
  uint32_t *perm=malloc(NL*4); /* prefix index of c -> suffix index of c = idx_p(reverse c) */
  for(u64 i=0;i<NL;i++){
    u64 m=mk[L][i], r=0; /* reverse */
    for(int t=0;t<L;t++) if(m>>t&1) r|=1ULL<<(L-1-t);
    u64 idx=0; int j=L;
    while(j>0){ if(r>>(j-1)&1){ idx+=F[j+1]; j-=2; } else j-=1; }
    perm[i]=(uint32_t)idx;
  }
  unsigned char *bad=malloc(NL);
  for(u64 i=0;i<NL;i++){u64 m=mk[L][i]; bad[i]=(L>1)&&(m&1)&&(m>>(L-1)&1);}
  /* init: j=0, P=1, S=F[L+2]; empty row index 0 */
  memset(A,0,F[L+2]*C*sizeof(E)); A[0]=1;
  for(int k=1;k<=K;k++){
    for(int j=0;j<L;j++){
      int m=L-j; u64 P=F[j+2], S=F[m+2], S1=F[m+1], S0=S-S1, Pprev=F[j+1];
      for(u64 ip=0;ip<P;ip++){
        E *src=A+ip*S*C, *dst=B+ip*S1*C;
        /* dst[is] = src[is] + (is<S0 ? src[S1+is] : 0) */
        E *src2=src+S1*C;
        for(u64 e=0;e<S0*C;e++) dst[e]=ADD(src[e],src2[e]);
        memcpy(dst+S0*C, src+S0*C, (S1-S0)*C*sizeof(E));
        if(ip<Pprev){
          E *d1=B+(P+ip)*S1*C;
          for(u64 is=0;is<S1;is++){
            E *s=src+is*C,*d=d1+is*C; d[0]=0;
            memcpy(d+1,s,(C-1)*sizeof(E));
          }
        }
      }
      E *t=A;A=B;B=t;
    }
    /* now A indexed by prefix order of length L (S=1). filter cyclic, permute */
    for(u64 i=0;i<NL;i++){ E *d=B+(u64)perm[i]*C; if(bad[i]) memset(d,0,C*sizeof(E)); else memcpy(d,A+i*C,C*sizeof(E));}
    E *t=A;A=B;B=t;
    printf("k %d",k); for(int c=0;c<C;c++) printf(" %llu",(unsigned long long)A[c]); printf("\n"); fflush(stdout);
  }
  return 0;
}
