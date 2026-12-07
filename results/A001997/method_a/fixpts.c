/* Burnside fixed-point counts for the 16-element group D4 x {id, reversal} acting on
   directed trails of length n (up to translation). Prints sum over the 15 non-identity elements. */
#include <stdio.h>
#include <stdlib.h>
typedef long long ll;
static int n, W; static unsigned char *H,*V;
static const int DX[4]={1,0,-1,0}, DY[4]={0,1,0,-1}; /* E N W S */
static int S[8][4]; /* action of D4 element on direction index */
static int g_s, g_r; static int d[64];
static int stepoff(int k){ return DX[k] + DY[k]*W; }
static unsigned char* edge(int v,int k){ /* edge from v in direction k */
  switch(k){case 0:return &H[v];case 2:return &H[v-1];case 1:return &V[v];default:return &V[v-W];}
}
static ll rec(int v,int i){
  if(i==n) return 1;
  ll s=0;
  for(int k=0;k<4;k++){
    if(g_r==0){ if(S[g_s][k]!=k) continue; }
    else { int j=n-1-i; if(j<i){ int f=S[g_s][(d[j]+2)&3]; if(f!=k) continue; if(S[g_s][(k+2)&3]!=d[j]) continue; }
           else if(j==i){ if(S[g_s][(k+2)&3]!=k) continue; } }
    unsigned char*e=edge(v,k); if(*e) continue;
    *e=1; d[i]=k; s+=rec(v+stepoff(k),i+1); *e=0;
  }
  return s;
}
int main(int argc,char**argv){
  n=atoi(argv[1]); W=2*n+5; H=calloc((size_t)W*W,1); V=calloc((size_t)W*W,1);
  for(int m=0;m<8;m++) for(int k=0;k<4;k++){ /* m<4: rotation by m*90; m>=4: reflection y->-y then rotate */
    int kk = (m<4)? k : ((4-k)&3); S[m][k]=(kk+(m&3))&3; }
  int o=(W/2)*W+W/2; ll tot=0;
  for(g_s=0;g_s<8;g_s++) for(g_r=0;g_r<2;g_r++){
    if(g_s==0&&g_r==0) continue;
    ll f=rec(o,0); tot+=f;
    fprintf(stderr,"n=%d s=%d r=%d fix=%lld\n",n,g_s,g_r,f);
  }
  printf("%d %lld\n",n,tot);
  return 0;
}
