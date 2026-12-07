/* Brute-force Redelmeier-style count of directed site animals on the bcc lattice
 * (source at origin, forward neighbours (x+-1, y+-1, z+1)). Usage: dirbcc N */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define R 24
#define IDX(x,y,z) ((((x)+R)*(2*R+1)+((y)+R))*(R+1)+(z))
static int N; static long long cnt[32];
static char *seen;
static void rec(int *untried, int nu, int size){
  cnt[size]++;
  if (size == N) return;
  int nu0 = nu;
  while (nu > 0) {
    int c = untried[--nu];
    int x = c / ((2*R+1)*(R+1)) - R, y = (c / (R+1)) % (2*R+1) - R, z = c % (R+1);
    int nw[2048]; memcpy(nw, untried, nu*sizeof(int)); int nn = nu, added[4], na = 0;
    for (int dx = -1; dx <= 1; dx += 2) for (int dy = -1; dy <= 1; dy += 2) {
      int d = IDX(x+dx, y+dy, z+1);
      if (!seen[d]) { seen[d] = 1; nw[nn++] = d; added[na++] = d; }
    }
    rec(nw, nn, size + 1);
    for (int k = 0; k < na; k++) seen[added[k]] = 0;
  }
  (void)nu0;
}
int main(int argc, char **argv){
  N = atoi(argv[1]); seen = calloc((size_t)(2*R+1)*(2*R+1)*(R+1), 1);
  int o = IDX(0,0,0); seen[o] = 1; int u[1] = { o };
  /* root must be in the animal: start with root chosen */
  int nw[8], nn = 0;
  for (int dx = -1; dx <= 1; dx += 2) for (int dy = -1; dy <= 1; dy += 2) { int d = IDX(dx,dy,1); seen[d] = 1; nw[nn++] = d; }
  (void)u; rec(nw, nn, 1);
  for (int n = 1; n <= N; n++) printf("%d %lld\n", n, cnt[n]);
  return 0;
}
