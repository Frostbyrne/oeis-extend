/* Variant of trails.c: per-vertex 4-bit used-edge mask M[v] (bit k = edge in direction k used; E N W S).
   T(n) = 4*(1 + 2*L(n)), L = #trails starting with E^k N (k>=1). */
#include <stdio.h>
#include <stdlib.h>
typedef unsigned long long u64;
static int W; static unsigned char *M; static int OFF[4];
static const unsigned char FREE[16]={4,3,3,2,3,2,2,1,3,2,2,1,2,1,1,0};
#define MARK(v,k,u) (M[v]^=(1<<(k)), M[u]^=(1<<(((k)+2)&3)))
static u64 dfs(int v,int r){
  unsigned m=M[v]; u64 s=0;
  if(r==3){
    for(int k=0;k<4;k++) if(!(m>>k&1)){ int u=v+OFF[k]; MARK(v,k,u); unsigned mu=M[u];
      for(int k2=0;k2<4;k2++) if(!(mu>>k2&1)){ int w=u+OFF[k2]; s+=FREE[M[w]|(1<<((k2+2)&3))]; }
      MARK(v,k,u); }
    return s;
  }
  if(r==2){
    for(int k=0;k<4;k++) if(!(m>>k&1)){ int u=v+OFF[k]; s+=FREE[M[u]|(1<<((k+2)&3))]; }
    return s;
  }
  for(int k=0;k<4;k++) if(!(m>>k&1)){ int u=v+OFF[k]; MARK(v,k,u); s+=dfs(u,r-1); MARK(v,k,u); }
  return s;
}
int main(int argc,char**argv){
  int n=atoi(argv[1]); if(n==0){printf("0 1\n");return 0;}
  W=2*n+5; M=calloc((size_t)W*W,1); OFF[0]=1;OFF[1]=W;OFF[2]=-1;OFF[3]=-W;
  int o=(W/2)*W+W/2; u64 L=0;
  for(int k=1;k<=n-1;k++){
    for(int j=0;j<k;j++) MARK(o+j,0,o+j+1);
    int v=o+k; MARK(v,1,v+W); int r=n-k-1;
    L += (r==0)?1:(r==1)?FREE[M[v+W]]:dfs(v+W,r);
    MARK(v,1,v+W); for(int j=0;j<k;j++) MARK(o+j,0,o+j+1);
  }
  unsigned __int128 T=(unsigned __int128)4*(1+2*(unsigned __int128)L);
  char buf[64]; int p=63; buf[p]=0; while(T){buf[--p]='0'+(int)(T%10);T/=10;}
  printf("%d %s\n",n,buf+p); return 0;
}
