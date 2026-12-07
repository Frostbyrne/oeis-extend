/* Same algorithm as helix.c, but memory-trimmed: state s stores only the coefficients of
 * z^pc(s)..z^M (pc = popcount; lower coefficients are identically zero since every
 * occupied site in the state carries a factor z). Arithmetic in Z/2^128.
 * Usage: helix2 L M T */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef unsigned __int128 u128;
static int L, M;
static void print128(u128 x){
  int neg = 0; if ((x >> 127) & 1) { neg = 1; x = (u128)0 - x; }
  char buf[64]; int k = 0; if (x == 0) buf[k++] = '0';
  while (x) { buf[k++] = '0' + (int)(x % 10); x /= 10; }
  if (neg) putchar('-'); while (k) putchar(buf[--k]);
}
static void rho_from_ratio(const u128 *num, const u128 *den, u128 *out){
  u128 *q = calloc(M+1, sizeof(u128));
  for (int n = 0; n <= M; n++) { u128 s = num[n]; for (int j = 1; j <= n; j++) s -= den[j]*q[n-j]; q[n] = s; }
  for (int n = 0; n <= M; n++) { u128 s = (u128)n * q[n]; for (int j = 1; j <= n; j++) s -= q[j]*out[n-j]; out[n] = s; }
  free(q);
}
static uint32_t *st; static size_t ns, cap;
static void gen(uint32_t val, int pos){ /* sorted ascending enumeration, pos from L-1 down */
  if (pos < 0) { if (ns == cap) { cap = cap ? 2*cap : 1024; st = realloc(st, cap*sizeof(uint32_t)); } st[ns++] = val; return; }
  gen(val, pos - 1);
  if (pos == L - 1 || !((val >> (pos + 1)) & 1)) gen(val | (1u << pos), pos - 1);
}
int main(int argc, char **argv){
  L = atoi(argv[1]); M = atoi(argv[2]); long T = atol(argv[3]);
  uint32_t mask = (L == 32) ? 0xffffffffu : ((1u << L) - 1);
  gen(0, L - 1);
  int32_t *n0 = malloc(ns*sizeof(int32_t)), *n1 = malloc(ns*sizeof(int32_t));
  size_t *off = malloc((ns+1)*sizeof(size_t)); unsigned char *lo_ = malloc(ns);
  off[0] = 0;
  for (size_t i = 0; i < ns; i++) {
    uint32_t b = st[i]; int p = __builtin_popcount(b); lo_[i] = (unsigned char)(p > M ? M+1 : p);
    off[i+1] = off[i] + (size_t)(M + 1 - lo_[i]);
    uint32_t c0 = (b << 1) & mask;
    size_t a = 0, h = ns; while (a < h) { size_t m = (a + h) / 2; if (st[m] < c0) a = m + 1; else h = m; }
    if (a >= ns || st[a] != c0) { fprintf(stderr, "bad\n"); return 1; }
    n0[i] = (int32_t)a;
    n1[i] = (!(b & 1) && !((b >> (L-1)) & 1)) ? (int32_t)a + 1 : -1;
    if (n1[i] >= 0 && st[n1[i]] != (c0 | 1)) { fprintf(stderr, "bad1\n"); return 1; }
  }
  free(st);
  size_t tot = off[ns];
  fprintf(stderr, "L=%d states=%zu M=%d T=%ld coeffs=%zu (%.2f GB total)\n", L, ns, M, T, tot, 2.0*tot*16/1e9);
  u128 *v = calloc(tot, sizeof(u128)), *w = calloc(tot, sizeof(u128));
  if (!v || !w) { fprintf(stderr, "oom\n"); return 1; }
  v[0] = 1;
  u128 *S[4]; for (int k = 0; k < 4; k++) S[k] = calloc(M+1, sizeof(u128));
  long marks[4] = { T - L, T - L + 1, T, T + 1 };
  for (long t = 1; t <= T + 1; t++) {
    memset(w, 0, tot*sizeof(u128));
    for (size_t i = 0; i < ns; i++) {
      int l = lo_[i]; const u128 *src = v + off[i] - l; /* src[k] valid for k in [l,M] */
      int j = n0[i]; u128 *d0 = w + off[j] - lo_[j];
      for (int k = l; k <= M; k++) d0[k] += src[k];
      if (n1[i] >= 0) { j = n1[i]; u128 *d1 = w + off[j] - lo_[j]; for (int k = l; k < M; k++) d1[k+1] += src[k]; }
    }
    u128 *tmp = v; v = w; w = tmp;
    for (int m = 0; m < 4; m++) if (t == marks[m])
      for (size_t i = 0; i < ns; i++) for (int k = lo_[i]; k <= M; k++) S[m][k] += v[off[i] + k - lo_[i]];
  }
  u128 *r1 = calloc(M+1, sizeof(u128)), *r2 = calloc(M+1, sizeof(u128));
  rho_from_ratio(S[1], S[0], r1); rho_from_ratio(S[3], S[2], r2);
  for (int n = 1; n <= M; n++) {
    u128 a1 = (n & 1) ? r1[n] : (u128)0 - r1[n], a2 = (n & 1) ? r2[n] : (u128)0 - r2[n];
    printf("%d ", n); print128(a2); printf(" %s\n", a1 == a2 ? "stable" : "UNSTABLE");
  }
  return 0;
}
