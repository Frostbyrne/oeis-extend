# OEIS edit for A005158

## DATA
The full list through a(24) is 338 characters, which is too long for the data field. The DATA line below goes through a(21) (240 characters with ", " separators). A b-file for n = 1..24 (terms.txt) will be uploaded.

1,2,3,10,25,140,588,5544,39204,622908,7422987,198846076,3994998436,180473355920,6114639226800,465904151957920,26624630345349136,3422048076740462480,329875369750496052300,71525763221287897903500,11631517400625923985305625

## Extensions
%E A005158 a(13)-a(24) from <contributor name>, Dec 07 2026

## Links
%H A005158 <contributor name>, <a href="/A005158/b005158.txt">Table of n, a(n) for n = 1..24</a>

## PROG
Method A is the shorter program (C, about 40 lines). It prints the count mod 2^128 and mod 2^61-1. The mod 2^128 value is already exact for every n <= 25, so no CRT is needed for the certified range n <= 24. Including the full listing may be too long. Suggested entry:

```
%o A005158 (C) /* transfer matrix, counts mod 2^128 and 2^61-1; combine by CRT */
%o A005158 /* Transfer-matrix count of half-turn symmetric ASMs (A005158), single-threaded.
%o A005158    State: column partial sums c in {0,1}^n plus row partial sum bit s (bit n).
%o A005158    Counts kept mod 2^128 (unsigned __int128) and mod p = 2^61-1; CRT done in Python.
%o A005158    Usage: htsasm n   -> prints "n lo128_decimal_hi_lo modp" */
%o A005158 #include <stdio.h>
%o A005158 #include <stdlib.h>
%o A005158 #include <stdint.h>
%o A005158 typedef unsigned __int128 u128;
%o A005158 static const uint64_t P = 2305843009213693951ULL;
%o A005158 static void pr128(u128 x){char b[50];int i=49;b[i]=0;if(!x)b[--i]='0';while(x){b[--i]='0'+(int)(x%10);x/=10;}printf("%s",b+i);}
%o A005158 int main(int argc,char**argv){
%o A005158   int n=atoi(argv[1]); int m=n/2; size_t N=(size_t)1<<n, S=(size_t)1<<n;
%o A005158   u128 *A=calloc(2*N,sizeof(u128)); uint64_t *B=calloc(2*N,sizeof(uint64_t));
%o A005158   if(!A||!B){fprintf(stderr,"oom\n");return 1;}
%o A005158   A[0]=1;B[0]=1;
%o A005158   for(int row=0;row<m;row++){
%o A005158     /* s=0 half holds current states; s=1 half zero */
%o A005158     for(int j=0;j<n;j++){
%o A005158       size_t bj=(size_t)1<<j;
%o A005158       for(size_t c=0;c<N;c++) if(!(c&bj)){
%o A005158         size_t i00=c, i11=c|bj|S;
%o A005158         u128 x=A[i00]+A[i11]; A[i00]=x; A[i11]=x;
%o A005158         uint64_t y=B[i00]+B[i11]; if(y>=P) y-=P; B[i00]=y; B[i11]=y;
%o A005158       }
%o A005158     }
%o A005158     for(size_t c=0;c<N;c++){A[c]=A[c|S];B[c]=B[c|S];A[c|S]=0;B[c|S]=0;}
%o A005158   }
%o A005158   u128 tot=0; uint64_t totp=0;
%o A005158   for(size_t c=0;c<N;c++){
%o A005158     if(!A[c]&&!B[c]) continue;
%o A005158     int ok=1;
%o A005158     if(n%2==0){
%o A005158       for(int j=0;j<n;j++){ if((((c>>j)&1)+((c>>(n-1-j))&1))!=1){ok=0;break;} }
%o A005158     } else {
%o A005158       int last=-1; /* need nonzero entries alternate +1,-1,...,+1 */
%o A005158       for(int j=0;j<n;j++){ int r=1-(int)((c>>j)&1)-(int)((c>>(n-1-j))&1);
%o A005158         if(r==0) continue; if(r==last){ok=0;break;} if(last==-1 && r!=1){ok=0;break;} last=r; }
%o A005158       if(last!=1) ok=0;
%o A005158     }
%o A005158     if(ok){tot+=A[c]; totp=(totp+B[c])%P;}
%o A005158   }
%o A005158   printf("%d ",n); pr128(tot); printf(" %llu\n",(unsigned long long)totp);
%o A005158   return 0;
%o A005158 }
```

(If the editors prefer, the PROG can be left out, since the existing formula already gives the terms.)

## Comment for the editors
The new terms a(13)-a(24) were computed by two independent single-threaded C programs. The first is a cell-by-cell transfer matrix with modular arithmetic and CRT. The second is a row-by-row monotone-triangle DP with exact 192-bit integers. Their results agree exactly. Both programs reproduce a(1)-a(12), and all values equal the proven Robbins product formula (Kuperberg; Razumov-Stroganov). Method B was also checked against a brute-force enumeration for n <= 7.
