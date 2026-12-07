/* Count directed trails (edge-self-avoiding walks) of length n on Z^2 from the origin: T(n) = A006817(n).
   Uses symmetry: T(n) = 4*(1 + 2*L(n)), L(n) = #trails whose first step is E and first non-E step is N. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef unsigned long long u64;
static int W;
static unsigned char *H, *V; /* H[v]: edge v--v+1, V[v]: edge v--v+W */
static u64 dfs(int v, int r){
  if(r==1) return (u64)(!H[v]) + (!H[v-1]) + (!V[v]) + (!V[v-W]);
  if(r==2){ /* inline last two levels */
    u64 s=0; int u;
    if(!H[v]){H[v]=1; u=v+1; s+=(u64)(!H[u])+(!H[u-1])+(!V[u])+(!V[u-W]); H[v]=0;}
    if(!H[v-1]){H[v-1]=1; u=v-1; s+=(u64)(!H[u])+(!H[u-1])+(!V[u])+(!V[u-W]); H[v-1]=0;}
    if(!V[v]){V[v]=1; u=v+W; s+=(u64)(!H[u])+(!H[u-1])+(!V[u])+(!V[u-W]); V[v]=0;}
    if(!V[v-W]){V[v-W]=1; u=v-W; s+=(u64)(!H[u])+(!H[u-1])+(!V[u])+(!V[u-W]); V[v-W]=0;}
    return s;
  }
  u64 s=0;
  if(!H[v]){H[v]=1; s+=dfs(v+1,r-1); H[v]=0;}
  if(!H[v-1]){H[v-1]=1; s+=dfs(v-1,r-1); H[v-1]=0;}
  if(!V[v]){V[v]=1; s+=dfs(v+W,r-1); V[v]=0;}
  if(!V[v-W]){V[v-W]=1; s+=dfs(v-W,r-1); V[v-W]=0;}
  return s;
}
int main(int argc,char**argv){
  int n=atoi(argv[1]);
  if(n==0){printf("0 1\n");return 0;}
  W=2*n+5; size_t sz=(size_t)W*W;
  H=calloc(sz,1); V=calloc(sz,1);
  int o=(W/2)*W+W/2;
  u64 L=0;
  for(int k=1;k<=n-1;k++){ /* k E-steps then N */
    for(int j=0;j<k;j++) H[o+j]=1;
    int v=o+k; V[v]=1;
    int r=n-k-1;
    L += (r==0)?1:dfs(v+W,r);
    V[v]=0; for(int j=0;j<k;j++) H[o+j]=0;
  }
  unsigned __int128 T=(unsigned __int128)4*(1+2*(unsigned __int128)L);
  char buf[64]; int p=63; buf[p]=0; if(T==0)buf[--p]='0'; while(T){buf[--p]='0'+(int)(T%10);T/=10;}
  printf("%d %s\n",n,buf+p);
  return 0;
}
