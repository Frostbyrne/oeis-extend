/* helix3: residue version of helix2 (MODE 0: mod 2^64, MODE 1: mod 2^61-1), combine with crt.py.
 * Same algorithm as helix.c, but memory-trimmed: state s stores only the coefficients of
 * z^pc(s)..z^M (pc = popcount; lower coefficients are identically zero since every
 * occupied site in the state carries a factor z). Arithmetic in Z/2^128.
 * Usage: helix3 L M T MODE */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
typedef uint64_t u128; /* element type: residue mod 2^64 (MODE 0) or mod P (MODE 1) */
static int MODE; static const uint64_t P = 2305843009213693951ULL; /* 2^61-1 */
static inline uint64_t ADD(uint64_t a, uint64_t b){ if (!MODE) return a + b; uint64_t c = a + b; return c >= P ? c - P : c; }
static inline uint64_t SUB(uint64_t a, uint64_t b){ if (!MODE) return a - b; return a >= b ? a - b : a + P - b; }
static inline uint64_t MUL(uint64_t a, uint64_t b){ if (!MODE) return a * b; return (uint64_t)(((unsigned __int128)a * b) % P); }
static int L, M;

static void rho_from_ratio(const u128 *num, const u128 *den, u128 *out){
  u128 *q = calloc(M+1, sizeof(u128));
  for (int n = 0; n <= M; n++) { u128 s = num[n]; for (int j = 1; j <= n; j++) s = SUB(s, MUL(den[j], q[n-j])); q[n] = s; }
  for (int n = 0; n <= M; n++) { u128 s = MUL((u128)n, q[n]); for (int j = 1; j <= n; j++) s = SUB(s, MUL(q[j], out[n-j])); out[n] = s; }
  free(q);
}
static uint64_t *st; static size_t ns, cap;
static void gen(uint64_t val, int pos){ /* sorted ascending enumeration, pos from L-1 down */
  if (pos < 0) { if (ns == cap) { cap = cap ? 2*cap : 1024; st = realloc(st, cap*sizeof(uint64_t)); } st[ns++] = val; return; }
  gen(val, pos - 1);
  if (pos == L - 1 || !((val >> (pos + 1)) & 1)) gen(val | (1ULL << pos), pos - 1);
}
int main(int argc, char **argv){
  L = atoi(argv[1]); M = atoi(argv[2]); long T = atol(argv[3]); MODE = atoi(argv[4]);
  if (L < 2 || L > 62) { fprintf(stderr, "L out of range\n"); return 1; }
  uint64_t mask = (1ULL << L) - 1; /* 64-bit states (L>=33 overflowed 32-bit) */
  gen(0, L - 1);
  int32_t *n0 = malloc(ns*sizeof(int32_t)), *n1 = malloc(ns*sizeof(int32_t));
  size_t *off = malloc((ns+1)*sizeof(size_t)); unsigned char *lo_ = malloc(ns);
  off[0] = 0;
  for (size_t i = 0; i < ns; i++) {
    uint64_t b = st[i]; int p = __builtin_popcountll(b); lo_[i] = (unsigned char)(p > M ? M+1 : p);
    off[i+1] = off[i] + (size_t)(M + 1 - lo_[i]);
    uint64_t c0 = (b << 1) & mask;
    size_t a = 0, h = ns; while (a < h) { size_t m = (a + h) / 2; if (st[m] < c0) a = m + 1; else h = m; }
    if (a >= ns || st[a] != c0) { fprintf(stderr, "bad\n"); return 1; }
    n0[i] = (int32_t)a;
    n1[i] = (!(b & 1) && !((b >> (L-1)) & 1)) ? (int32_t)a + 1 : -1;
    if (n1[i] >= 0 && st[n1[i]] != (c0 | 1)) { fprintf(stderr, "bad1\n"); return 1; }
  }
  free(st);
  size_t tot = off[ns];
  fprintf(stderr, "L=%d states=%zu M=%d T=%ld coeffs=%zu (%.2f GB total)\n", L, ns, M, T, tot, 2.0*tot*8/1e9);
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
      for (int k = l; k <= M; k++) d0[k] = ADD(d0[k], src[k]);
      if (n1[i] >= 0) { j = n1[i]; u128 *d1 = w + off[j] - lo_[j]; for (int k = l; k < M; k++) d1[k+1] = ADD(d1[k+1], src[k]); }
    }
    u128 *tmp = v; v = w; w = tmp;
    for (int m = 0; m < 4; m++) if (t == marks[m])
      for (size_t i = 0; i < ns; i++) for (int k = lo_[i]; k <= M; k++) S[m][k] = ADD(S[m][k], v[off[i] + k - lo_[i]]);
  }
  u128 *r1 = calloc(M+1, sizeof(u128)), *r2 = calloc(M+1, sizeof(u128));
  rho_from_ratio(S[1], S[0], r1); rho_from_ratio(S[3], S[2], r2);
  for (int n = 1; n <= M; n++) {
    u128 a1 = (n & 1) ? r1[n] : SUB(0, r1[n]), a2 = (n & 1) ? r2[n] : SUB(0, r2[n]);
    printf("%d %llu %s\n", n, (unsigned long long)a2, a1 == a2 ? "stable" : "UNSTABLE");
  }
  return 0;
}
