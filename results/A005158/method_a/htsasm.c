/* Transfer-matrix count of half-turn symmetric ASMs (A005158), single-threaded.
   State: column partial sums c in {0,1}^n plus row partial sum bit s (bit n).
   Counts kept mod 2^128 (unsigned __int128) and mod p = 2^61-1; CRT done in Python.
   Usage: htsasm n   -> prints "n lo128_decimal_hi_lo modp" */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static const uint64_t P = 2305843009213693951ULL;
static void pr128(u128 x){char b[50];int i=49;b[i]=0;if(!x)b[--i]='0';while(x){b[--i]='0'+(int)(x%10);x/=10;}printf("%s",b+i);}
int main(int argc,char**argv){
  int n=atoi(argv[1]); int m=n/2; size_t N=(size_t)1<<n, S=(size_t)1<<n;
  u128 *A=calloc(2*N,sizeof(u128)); uint64_t *B=calloc(2*N,sizeof(uint64_t));
  if(!A||!B){fprintf(stderr,"oom\n");return 1;}
  A[0]=1;B[0]=1;
  for(int row=0;row<m;row++){
    /* s=0 half holds current states; s=1 half zero */
    for(int j=0;j<n;j++){
      size_t bj=(size_t)1<<j;
      for(size_t c=0;c<N;c++) if(!(c&bj)){
        size_t i00=c, i11=c|bj|S;
        u128 x=A[i00]+A[i11]; A[i00]=x; A[i11]=x;
        uint64_t y=B[i00]+B[i11]; if(y>=P) y-=P; B[i00]=y; B[i11]=y;
      }
    }
    for(size_t c=0;c<N;c++){A[c]=A[c|S];B[c]=B[c|S];A[c|S]=0;B[c|S]=0;}
  }
  u128 tot=0; uint64_t totp=0;
  for(size_t c=0;c<N;c++){
    if(!A[c]&&!B[c]) continue;
    int ok=1;
    if(n%2==0){
      for(int j=0;j<n;j++){ if((((c>>j)&1)+((c>>(n-1-j))&1))!=1){ok=0;break;} }
    } else {
      int last=-1; /* need nonzero entries alternate +1,-1,...,+1 */
      for(int j=0;j<n;j++){ int r=1-(int)((c>>j)&1)-(int)((c>>(n-1-j))&1);
        if(r==0) continue; if(r==last){ok=0;break;} if(last==-1 && r!=1){ok=0;break;} last=r; }
      if(last!=1) ok=0;
    }
    if(ok){tot+=A[c]; totp=(totp+B[c])%P;}
  }
  printf("%d ",n); pr128(tot); printf(" %llu\n",(unsigned long long)totp);
  return 0;
}
