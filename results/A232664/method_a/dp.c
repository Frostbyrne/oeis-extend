/* A232664: number of permutations of 1..n-1 with no proper prefix sum == 0 mod n.
   Subset DP: f[S] = sum_{x in S} f[S\{x}], f[{}]=1, and f[S]=0 for nonempty proper S
   with sum(S) == 0 mod n. a(n) = f[full].
   MODE 0: exact unsigned __int128. MODE 1: arithmetic mod 2^64. MODE 2: mod prime P. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#ifndef MODE
#define MODE 0
#endif
#if MODE==0
typedef unsigned __int128 T;
#else
typedef uint64_t T;
#endif
static const uint64_t P = 18446744073709551557ULL; /* largest prime < 2^64 */
static void pr128(unsigned __int128 v){char b[64];int i=63;b[i]=0;if(!v){puts("0");return;}
 while(v){b[--i]='0'+(int)(v%10);v/=10;}puts(b+i);}
int main(int argc,char**argv){
  int n=atoi(argv[1]); int m=n-1;
  if(n==1){puts("1");return 0;}
  size_t N=(size_t)1<<m;
  T *f=malloc(N*sizeof(T)); if(!f){fprintf(stderr,"oom\n");return 1;}
  unsigned char *sm=malloc(N); /* sum mod n per subset */
  if(!sm){fprintf(stderr,"oom\n");return 1;}
  sm[0]=0; f[0]=1;
  for(size_t S=1;S<N;S++){
    int low=__builtin_ctzll(S);
    sm[S]=(unsigned char)((sm[S&(S-1)]+low+1)%n);
    if(S!=N-1 && sm[S]==0){f[S]=0;continue;}
    T acc=0; size_t R=S;
    while(R){int b=__builtin_ctzll(R);R&=R-1;
#if MODE==2
      unsigned __int128 t=(unsigned __int128)acc+f[S^((size_t)1<<b)]; acc=(T)(t%P);
#else
      acc+=f[S^((size_t)1<<b)];
#endif
    }
    f[S]=acc;
  }
#if MODE==0
  pr128(f[N-1]);
#else
  printf("%llu\n",(unsigned long long)f[N-1]);
#endif
  return 0;
}
