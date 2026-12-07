/* Hard-square lattice gas on a helical strip of width L (site i adjacent to i-1, i-L).
 * Site-by-site transfer matrix, power iteration from the empty boundary, formal power
 * series in z truncated at z^M, exact arithmetic in Z/2^128 (wraparound unsigned __int128).
 * kappa = S_{T+1}/S_T (series division, constant term 1 so exact mod 2^128),
 * rho = z kappa'/kappa,  a(n) = (-1)^(n+1) [z^n] rho.
 * Usage: helix L M T   (prints a(1..M) for steps T, and also for T-L as a convergence check)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int L, M;
static void print128(u128 x){ /* signed interpretation */
  int neg = 0; if ((x >> 127) & 1) { neg = 1; x = (u128)0 - x; }
  char buf[64]; int k = 0; if (x == 0) buf[k++] = '0';
  while (x) { buf[k++] = '0' + (int)(x % 10); x /= 10; }
  if (neg) putchar('-'); while (k) putchar(buf[--k]);
}
static void series_from_ratio(const u128 *num, const u128 *den, u128 *out){
  /* out = z * kappa'/kappa where kappa = num/den; kappa'/kappa = num'/num - den'/den */
  u128 *q = calloc(M+1, sizeof(u128));
  /* kappa = num/den */
  for (int n = 0; n <= M; n++) { u128 s = num[n]; for (int j = 1; j <= n; j++) s -= den[j]*q[n-j]; q[n] = s; }
  /* rho = z q'/q : r*q = z q' */
  for (int n = 0; n <= M; n++) { u128 s = (u128)n * q[n]; for (int j = 1; j <= n; j++) s -= q[j]*out[n-j]; out[n] = s; }
  free(q);
}
int main(int argc, char **argv){
  L = atoi(argv[1]); M = atoi(argv[2]); long T = atol(argv[3]);
  uint32_t mask = (L == 32) ? 0xffffffffu : ((1u << L) - 1);
  /* enumerate states: L-bit strings with no two adjacent 1s, sorted by value */
  size_t cap = 1 << 20, ns = 0; uint32_t *st = malloc(cap * sizeof(uint32_t));
  /* recursive-free enumeration by iterating values with skip: build via DFS stack */
  { /* DFS over bit positions from high to low to produce sorted order */
    int depth; uint32_t val; 
    struct { uint32_t v; int pos; } stk[80]; int sp = 0;
    stk[sp].v = 0; stk[sp].pos = L - 1; sp++;
    while (sp) {
      sp--; val = stk[sp].v; depth = stk[sp].pos;
      if (depth < 0) { if (ns == cap) { cap *= 2; st = realloc(st, cap * sizeof(uint32_t)); } st[ns++] = val; continue; }
      /* push bit=1 first so bit=0 popped first (sorted ascending) */
      if (!((val >> (depth + 1)) & 1) || depth == L - 1) { stk[sp].v = val | (1u << depth); stk[sp].pos = depth - 1; sp++; }
      stk[sp].v = val; stk[sp].pos = depth - 1; sp++;
    }
  }
  fprintf(stderr, "L=%d states=%zu M=%d T=%ld\n", L, ns, M, T);
  int32_t *n0 = malloc(ns * sizeof(int32_t)), *n1 = malloc(ns * sizeof(int32_t));
  for (size_t i = 0; i < ns; i++) {
    uint32_t b = st[i];
    uint32_t c0 = (b << 1) & mask;
    size_t lo = 0, hi = ns; while (lo < hi) { size_t mid = (lo + hi) / 2; if (st[mid] < c0) lo = mid + 1; else hi = mid; }
    if (lo >= ns || st[lo] != c0) { fprintf(stderr, "bad state\n"); return 1; }
    n0[i] = (int32_t)lo;
    /* new site may be occupied iff newest bit (bit0) = 0 and oldest bit (bit L-1) = 0 */
    if (!(b & 1) && !((b >> (L - 1)) & 1)) n1[i] = (int32_t)lo + 1; /* c0|1 is next in sorted order? verify */
    else n1[i] = -1;
    if (n1[i] >= 0) { if ((size_t)n1[i] >= ns || st[n1[i]] != (c0 | 1)) { fprintf(stderr, "bad n1\n"); return 1; } }
  }
  free(st);
  size_t W = (size_t)(M + 1);
  u128 *v = calloc(ns * W, sizeof(u128)), *w = calloc(ns * W, sizeof(u128));
  if (!v || !w) { fprintf(stderr, "oom\n"); return 1; }
  v[0] = 1; /* state 0 = empty */
  u128 *S[4]; for (int k = 0; k < 4; k++) S[k] = calloc(W, sizeof(u128));
  long marks[4] = { T - L, T - L + 1, T, T + 1 };
  for (long t = 1; t <= T + 1; t++) {
    memset(w, 0, ns * W * sizeof(u128));
    for (size_t i = 0; i < ns; i++) {
      u128 *src = v + i * W; u128 *d0 = w + (size_t)n0[i] * W;
      for (int k = 0; k <= M; k++) d0[k] += src[k];
      if (n1[i] >= 0) { u128 *d1 = w + (size_t)n1[i] * W; for (int k = 0; k < M; k++) d1[k + 1] += src[k]; }
    }
    u128 *tmp = v; v = w; w = tmp;
    for (int m = 0; m < 4; m++) if (t == marks[m]) {
      for (size_t i = 0; i < ns; i++) for (int k = 0; k <= M; k++) S[m][k] += v[i * W + k];
    }
  }
  u128 *r1 = calloc(W, sizeof(u128)), *r2 = calloc(W, sizeof(u128));
  series_from_ratio(S[1], S[0], r1);
  series_from_ratio(S[3], S[2], r2);
  for (int n = 1; n <= M; n++) {
    u128 a1 = (n & 1) ? r1[n] : (u128)0 - r1[n];
    u128 a2 = (n & 1) ? r2[n] : (u128)0 - r2[n];
    printf("%d ", n); print128(a2); printf(" %s\n", a1 == a2 ? "stable" : "UNSTABLE");
  }
  return 0;
}
