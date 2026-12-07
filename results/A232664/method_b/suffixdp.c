/* Method B for A232664: SUFFIX formulation, push-style DP, modular arithmetic.
   A permutation of {1..m}, m=n-1, has a proper prefix with sum = 0 mod n iff the
   complementary nonempty proper suffix set T has sum(T) = tot (mod n), tot = m(m+1)/2 mod n.
   h[T] = number of orderings of T (read as the tail of the permutation) such that no
   nonempty proper suffix-set T' of the permutation with T' subset-closure... concretely:
   every suffix set U (nonempty, != full) appearing satisfies sum(U) != tot.
   Bits of T correspond to elements 1..m. Push: h[T | x] += h[T] for x not in T.
   Counts are reduced mod p (given on command line); CRT done in Python.
   Usage: suffixdp n p */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
int main(int argc,char**argv){
  int n=atoi(argv[1]); uint64_t p=strtoull(argv[2],0,10);
  int m=n-1; uint64_t N=1ULL<<m, full=N-1;
  int tot=(int)(((long)m*(m+1)/2)%n);
  uint64_t *h=calloc(N,sizeof(uint64_t)); if(!h){fprintf(stderr,"oom\n");return 1;}
  int lb = m<16? m:16; uint64_t L=1ULL<<lb, H=N>>lb;
  unsigned char *sl=malloc(L), *sh=malloc(H?H:1);
  for(uint64_t i=0;i<L;i++){int s=0;for(int b=0;b<lb;b++) if(i>>b&1) s+=b+1; sl[i]=s%n;}
  for(uint64_t i=0;i<H;i++){int s=0;for(int b=0;b<m-lb;b++) if(i>>b&1) s+=b+1+lb; sh[i]=s%n;}
  h[0]=1%p;
  for(uint64_t hi=0;hi<H;hi++){ int shv=sh[hi];
    for(uint64_t lo=0;lo<L;lo++){
      uint64_t T=(hi<<lb)|lo;
      if(T!=0 && T!=full){ int s=sl[lo]+shv; if(s>=n) s-=n; if(s==tot){h[T]=0;continue;} }
      uint64_t v=h[T]; if(!v) continue;
      uint64_t c=full&~T;
      while(c){ uint64_t b=c&(-c); c^=b; uint64_t *t=&h[T|b]; uint64_t w=*t+v; if(w>=p||w<*t) w-=p; *t=w; }
    }}
  printf("%llu\n",(unsigned long long)h[full]);
  return 0;
}
