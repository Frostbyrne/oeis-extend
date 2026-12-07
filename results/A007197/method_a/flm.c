/* Finite-lattice method for hard squares (NN exclusion on Z^2), all arithmetic mod p.
   Usage: flm s p   -> prints n and  sum_R a_R [z^n] (z Z_R'/Z_R) mod p, n=1..s-1
   Rectangles w x l (w<=l) with s-3 <= w+l <= s, Enting weights +1,-3,+3,-1 for w+l = s,s-1,s-2,s-3;
   both orientations counted (factor 2 if w!=l). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u64; typedef unsigned __int128 u128;
static u64 P; static int K;
static u64 cnt[64];
static u64 *lists[64]; /* fib strings of length L in increasing order */
static u64 frank(u64 x){u64 r=0;int j=0;while(x){if(x&1)r+=cnt[j];x>>=1;j++;}return r;}
static void build(int L){
  u64 n=cnt[L]; lists[L]=malloc(n*sizeof(u64));
  if(L==0){lists[0][0]=0;return;}
  if(L==1){lists[1][0]=0;lists[1][1]=1;return;}
  u64 a=cnt[L-1]; memcpy(lists[L],lists[L-1],a*8);
  for(u64 k=0;k<cnt[L-2];k++) lists[L][a+k]=lists[L-2][k]|(1ULL<<(L-1));
}
static inline u64 addm(u64 a,u64 b){u64 c=a+b; return c>=P?c-P:c;}
static u64 mulm(u64 a,u64 b){return (u64)((u128)a*b%P);}
int main(int argc,char**argv){
  int s=atoi(argv[1]); P=strtoull(argv[2],0,10); K=s-1;
  cnt[0]=1;cnt[1]=2;for(int i=2;i<64;i++)cnt[i]=cnt[i-1]+cnt[i-2];
  int W=s/2; for(int L=0;L<=W;L++) build(L);
  u64 *tot=calloc(K+1,8);
  int KK=K+1;
  for(int w=1;w<=W;w++){
    int lmax=s-w; if(lmax<w) continue;
    u64 maxS=0; for(int i=0;i<=w;i++){u64 c=cnt[i]*cnt[w-i]; if(c>maxS)maxS=c;}
    u64 *A=calloc(maxS*KK,8),*B=calloc(maxS*KK,8);
    A[0]=1; /* empty state, S_0 index 0 */
    u64 *hr=malloc(cnt[w]*8);
    for(int l=1;l<=lmax;l++){
      for(int i=0;i<w;i++){
        u64 nS=cnt[i+1]*cnt[w-i-1]; memset(B,0,nS*KK*8);
        int hl=w-i; u64 nh=cnt[hl], nl=cnt[i], nl1=cnt[i+1];
        for(u64 h=0;h<nh;h++) hr[h]=frank(lists[hl][h]>>1);
        for(u64 h=0;h<nh;h++){
          u64 hi=lists[hl][h]; int left=hi&1; u64 nhr=hr[h];
          for(u64 lo=0;lo<nl;lo++){
            u64 lm=lists[i][lo];
            u64 *src=A+(lo+nl*h)*KK;
            u64 *d0=B+(lo+nl1*nhr)*KK;
            for(int k=0;k<KK;k++) d0[k]=addm(d0[k],src[k]);
            if(!left && !(i>0 && ((lm>>(i-1))&1))){
              u64 *d1=B+(lo+nl+nl1*nhr)*KK;
              for(int k=0;k<K;k++) d1[k+1]=addm(d1[k+1],src[k]);
            }
          }
        }
        u64*t=A;A=B;B=t;
      }
      if(l<w) continue;
      int sm=w+l; if(sm<s-3) continue;
      long wt = (sm==s)?1:(sm==s-1)?-3:(sm==s-2)?3:-1;
      if(w!=l) wt*=2;
      u64 *Z=calloc(KK,8);
      for(u64 m=0;m<cnt[w];m++) for(int k=0;k<KK;k++) Z[k]=addm(Z[k],A[m*KK+k]);
      /* Q = z Z'/Z */
      u64 *Q=calloc(KK,8);
      for(int n=1;n<=K;n++){
        u64 q=mulm(n%P,Z[n]);
        for(int k=1;k<n;k++) q=(q+P-mulm(Q[k],Z[n-k]))%P;
        Q[n]=q;
      }
      u64 wm = wt>=0 ? (u64)wt : P-(u64)(-wt);
      for(int n=1;n<=K;n++) tot[n]=(tot[n]+mulm(wm,Q[n]))%P;
      free(Z);free(Q);
    }
    free(A);free(B);free(hr);
    fprintf(stderr,"w=%d done\n",w);
  }
  for(int n=1;n<=K;n++) printf("%d %llu\n",n,(unsigned long long)tot[n]);
  return 0;
}
