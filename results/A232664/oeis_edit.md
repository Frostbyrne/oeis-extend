# OEIS edit for A232664

%S/T/U (DATA), new terms appended up to a(23):
```
1, 1, 2, 4, 16, 56, 408, 2376, 19920, 156096, 1711680, 16851072, 216434304, 2557907712, 38102969088, 533788107264, 8976541040640, 142225454868480, 2700504472596480, 48518367759912960, 1011586139554498560, 20136971574572175360, 462550780169809182720
```
(248 characters.) Adding a(24) would go over about 260 characters, so a b-file with a(1)-a(30) will be uploaded (terms.txt).

%E line:
```
a(16)-a(30) from <contributor name>, Dec 07 2026
```

PROG (method A, subset DP in C; the shorter of the two programs). MODE 0 is exact for n <= 29.
```
(C)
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
```

Keywords: keep "nonn,more"; more terms can still be computed.

Comment for editors:
> a(16)-a(30) were computed by two separately written programs, which agree on every term. (A) A prefix-set subset DP in C, exact with unsigned 128-bit integers for n <= 29, and CRT mod 2^64 and 2^64-59 for n = 30. (B) A suffix-set push DP mod the primes 2^61-1 and 2^62-57 combined by CRT, checked against a third prime 2^62-87 and the bound (n-1)!. Both reproduce a(1)-a(15), and B also has an exhaustive check for n <= 10. a(30) comes only from modular CRT in both programs. Each CRT modulus is larger than 29!.
