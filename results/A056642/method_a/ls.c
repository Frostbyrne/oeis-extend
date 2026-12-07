// A056642: number of linear spaces on n labeled points.
// Method: generate isomorphism classes of linear spaces level by level by one-point
// extension (new point added to a set I of pairwise disjoint lines; all other points
// get a new 2-line with it). Weight w_T (= number of labeled copies) is accumulated as
// w_T = sum_{S,I: S+I ~ T} w_S, which needs only canonical forms, no automorphism groups.
// a(k) = sum of weights at level k. Beyond the last stored level L:
//   a(L+1) = sum_S w_S * D(S), D(S) = #sets of pairwise disjoint lines (incl. empty)
//   a(L+2) = sum_S w_S * sum_I D(S+I), with D(S+I) computed from h_S by inclusion-exclusion.
// Canonical form: partition refinement + individualization search, with pruning by
// "twin" transpositions (x y) that are automorphisms. Leaf certificate = sorted line masks.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define MAXN 13
#define MAXL 80
typedef unsigned __int128 u128;
typedef uint16_t mask_t;

static int cmp16(const void *a, const void *b) {
  mask_t x = *(const mask_t *)a, y = *(const mask_t *)b; return (x > y) - (x < y);
}
static inline uint64_t mix(uint64_t x) {
  x += 0x9e3779b97f4a7c15ULL; x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
  x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL; return x ^ (x >> 31);
}

/* ---------- canonical form ---------- */
static int cn, cnl; static mask_t cl[MAXL];
static mask_t best[MAXL]; static int havebest;
static int twin[MAXN];
static long long leaves;

static int refine(int *col) {  // returns number of cells; col normalized to 0..cells-1
  int ncell_old = -1;
  for (;;) {
    uint64_t lh[MAXL], sig[MAXN];
    for (int l = 0; l < cnl; l++) {
      uint64_t h = 0; mask_t m = cl[l];
      while (m) { int p = __builtin_ctz(m); m &= m - 1; h += mix(col[p] + 1000); }
      lh[l] = mix(h);
    }
    for (int p = 0; p < cn; p++) sig[p] = 0;
    for (int l = 0; l < cnl; l++) {
      mask_t m = cl[l]; uint64_t g = mix(lh[l] ^ 0x1234567ULL);
      while (m) { int p = __builtin_ctz(m); m &= m - 1; sig[p] += g; }
    }
    // sort points by (col, sig)
    int ord[MAXN]; for (int i = 0; i < cn; i++) ord[i] = i;
    for (int i = 1; i < cn; i++) {
      int x = ord[i], j = i - 1;
      while (j >= 0 && (col[ord[j]] > col[x] || (col[ord[j]] == col[x] && sig[ord[j]] > sig[x]))) { ord[j + 1] = ord[j]; j--; }
      ord[j + 1] = x;
    }
    int nc[MAXN], c = 0;
    for (int i = 0; i < cn; i++) {
      if (i > 0 && (col[ord[i]] != col[ord[i - 1]] || sig[ord[i]] != sig[ord[i - 1]])) c++;
      nc[ord[i]] = c;
    }
    int ncell = c + 1;
    for (int p = 0; p < cn; p++) col[p] = nc[p];
    if (ncell == ncell_old || ncell == cn) return ncell;
    ncell_old = ncell;
  }
}

static void search(int *col) {
  int ncell = refine(col);
  if (ncell == cn) {
    leaves++;
    mask_t cur[MAXL];
    for (int l = 0; l < cnl; l++) {
      mask_t m = cl[l], r = 0;
      while (m) { int p = __builtin_ctz(m); m &= m - 1; r |= (mask_t)(1u << col[p]); }
      cur[l] = r;
    }
    qsort(cur, cnl, sizeof(mask_t), cmp16);
    if (!havebest || memcmp(cur, best, cnl * sizeof(mask_t)) < 0) { memcpy(best, cur, cnl * sizeof(mask_t)); havebest = 1; }
    // note: memcmp on little-endian uint16 is not numeric order, but it is a fixed total order: fine.
    return;
  }
  int cnt[MAXN] = {0};
  for (int p = 0; p < cn; p++) cnt[col[p]]++;
  int target = -1;
  for (int c = 0; c < ncell; c++) if (cnt[c] > 1) { target = c; break; }
  int tried[MAXN] = {0};
  for (int x = 0; x < cn; x++) {
    if (col[x] != target) continue;
    if (tried[twin[x]]) continue;
    tried[twin[x]] = 1;
    int nc[MAXN];
    for (int p = 0; p < cn; p++) nc[p] = 2 * col[p] + ((col[p] == target && p != x) ? 1 : 0);
    search(nc);
  }
}

static uint8_t lineset[1 << MAXN];
static void compute_twins(void) {
  for (int l = 0; l < cnl; l++) lineset[cl[l]] = 1;
  for (int p = 0; p < cn; p++) twin[p] = p;
  for (int x = 0; x < cn; x++) {
    if (twin[x] != x) continue;
    for (int y = x + 1; y < cn; y++) {
      if (twin[y] != y) continue;
      int ok = 1;
      for (int l = 0; l < cnl && ok; l++) {
        mask_t m = cl[l]; int hx = (m >> x) & 1, hy = (m >> y) & 1;
        if (hx != hy) { mask_t s = m ^ (mask_t)((1u << x) | (1u << y)); if (!lineset[s]) ok = 0; }
      }
      if (ok) twin[y] = x;
    }
  }
  for (int l = 0; l < cnl; l++) lineset[cl[l]] = 0;
}

static void canon(int n, int nl, const mask_t *lines, mask_t *out) {
  cn = n; cnl = nl; memcpy(cl, lines, nl * sizeof(mask_t));
  compute_twins();
  havebest = 0;
  int col[MAXN]; for (int p = 0; p < n; p++) col[p] = 0;
  search(col);
  memcpy(out, best, nl * sizeof(mask_t));
}

/* ---------- storage of a level ---------- */
typedef struct { int nl; mask_t ln[MAXL]; } rec_t;
typedef struct { int n; long cnt, cap; rec_t *r; uint64_t *w; long *ht; long hsz; } level_t;

static uint64_t hrec(int nl, const mask_t *m) {
  uint64_t h = mix(nl); for (int i = 0; i < nl; i++) h = mix(h ^ m[i]); return h;
}
static void lv_init(level_t *L, int n, long hsz) {
  L->n = n; L->cnt = 0; L->cap = 1024; L->r = malloc(L->cap * sizeof(rec_t)); L->w = malloc(L->cap * 8);
  L->hsz = hsz; L->ht = malloc(hsz * sizeof(long)); for (long i = 0; i < hsz; i++) L->ht[i] = -1;
}
static void lv_add(level_t *L, int nl, const mask_t *m, uint64_t w) {
  uint64_t h = hrec(nl, m); long i = h & (L->hsz - 1);
  while (L->ht[i] >= 0) {
    rec_t *r = &L->r[L->ht[i]];
    if (r->nl == nl && !memcmp(r->ln, m, nl * sizeof(mask_t))) { L->w[L->ht[i]] += w; return; }
    i = (i + 1) & (L->hsz - 1);
  }
  if (L->cnt == L->cap) { L->cap *= 2; L->r = realloc(L->r, L->cap * sizeof(rec_t)); L->w = realloc(L->w, L->cap * 8); }
  L->r[L->cnt].nl = nl; memcpy(L->r[L->cnt].ln, m, nl * sizeof(mask_t)); L->w[L->cnt] = w;
  L->ht[i] = L->cnt++;
  if (L->cnt * 2 > L->hsz) { fprintf(stderr, "hash table full\n"); exit(1); }
}

/* ---------- extension enumeration ---------- */
static level_t *dst; static int sn, snl; static mask_t sl[MAXL]; static uint64_t sw;
static int chosen[MAXL], nch; static long long next_ext;
static void emit(void) {
  mask_t T[MAXL]; int tn = 0; mask_t cov = 0; mask_t q = (mask_t)(1u << sn);
  int inI[MAXL] = {0};
  for (int i = 0; i < nch; i++) inI[chosen[i]] = 1;
  for (int l = 0; l < snl; l++) { if (inI[l]) { T[tn++] = sl[l] | q; cov |= sl[l]; } else T[tn++] = sl[l]; }
  for (int x = 0; x < sn; x++) if (!((cov >> x) & 1)) T[tn++] = (mask_t)((1u << x) | q);
  mask_t c[MAXL]; canon(sn + 1, tn, T, c);
  lv_add(dst, tn, c, sw); next_ext++;
}
static void enum_ind(int idx, mask_t used) {
  if (idx == snl) { emit(); return; }
  enum_ind(idx + 1, used);
  if (!(sl[idx] & used)) { chosen[nch++] = idx; enum_ind(idx + 1, used | sl[idx]); nch--; }
}

/* ---------- D via mask DP, and two-step count ---------- */
static uint64_t h[1 << MAXN];
static void compute_h(int n, int nl, const mask_t *lines) {
  mask_t thr[MAXN][MAXL]; int nthr[MAXN] = {0};
  for (int l = 0; l < nl; l++) { mask_t m = lines[l]; int p = __builtin_ctz(m); thr[p][nthr[p]++] = m; }
  // lines indexed by lowest point suffices: for mask M with lowest point p, lines through p
  // contained in M have p as their lowest point.
  h[0] = 1;
  for (int M = 1; M < (1 << n); M++) {
    int p = __builtin_ctz(M); uint64_t s = h[M & (M - 1)];
    for (int j = 0; j < nthr[p]; j++) if ((thr[p][j] & M) == thr[p][j]) s += h[M & ~thr[p][j]];
    h[M] = s;
  }
}
// sum over independent sets I of D(S+I)
static int gn, gnl; static mask_t gl[MAXL]; static mask_t Il[MAXL]; static int nI;
static u128 sumD2;
static uint64_t gI(mask_t M) {  // # disjoint sets of S-lines within M avoiding lines of I
  int64_t s = 0;
  for (int J = 0; J < (1 << nI); J++) {
    mask_t u = 0; int ok = 1;
    for (int i = 0; i < nI; i++) if ((J >> i) & 1) { u |= Il[i]; }
    if ((u & M) != u) ok = 0;
    if (!ok) continue;
    if (__builtin_popcount(J) & 1) s -= (int64_t)h[M & ~u]; else s += (int64_t)h[M & ~u];
  }
  return (uint64_t)s;
}
static void ind2(int idx, mask_t used) {
  if (idx == gnl) {
    mask_t full = (mask_t)((1u << gn) - 1);
    uint64_t d = gI(full);
    for (int i = 0; i < nI; i++) d += gI(full & ~Il[i]);
    for (int x = 0; x < gn; x++) if (!((used >> x) & 1)) d += gI(full & ~(mask_t)(1u << x));
    sumD2 += d; return;
  }
  ind2(idx + 1, used);
  if (!(gl[idx] & used)) { Il[nI++] = gl[idx]; ind2(idx + 1, used | gl[idx]); nI--; }
}

// Closed form of sum_I D(S+I) (derived by swapping the I and J sums, see README):
//   sum_R s(R) * [ h(R)^2 + sum_{lines L subset R} h(R\L)^2 + sum_{x in R} h(R\x)^2 ]
// s(R) = sum over sets J of disjoint lines with union = complement(R) of (-1)^|J|.
static int64_t sx[1 << MAXN];
static u128 fast_sumD2(int n, int nl, const mask_t *lines) {
  mask_t thr[MAXN][MAXL]; int nthr[MAXN] = {0};
  for (int l = 0; l < nl; l++) { mask_t m = lines[l]; int p = __builtin_ctz(m); thr[p][nthr[p]++] = m; }
  int full = (1 << n) - 1;
  sx[0] = 1;
  for (int C = 1; C <= full; C++) {
    int p = __builtin_ctz(C); int64_t s = 0;
    for (int j = 0; j < nthr[p]; j++) if ((thr[p][j] & C) == thr[p][j]) s -= sx[C & ~thr[p][j]];
    sx[C] = s;
  }
  __int128 tot = 0;
  for (int R = 0; R <= full; R++) {
    int64_t s = sx[full & ~R]; if (!s) continue;
    u128 t = (u128)h[R] * h[R];
    for (int l = 0; l < nl; l++) if ((lines[l] & R) == lines[l]) { uint64_t v = h[R & ~lines[l]]; t += (u128)v * v; }
    int m = R; while (m) { int x = __builtin_ctz(m); m &= m - 1; uint64_t v = h[R & ~(1 << x)]; t += (u128)v * v; }
    tot += (__int128)s * (__int128)t;
  }
  return (u128)tot;
}

static void pr128(u128 x) {
  char buf[64]; int i = 63; buf[i] = 0;
  if (x == 0) buf[--i] = '0';
  while (x) { buf[--i] = '0' + (int)(x % 10); x /= 10; }
  printf("%s", buf + i);
}

int main(int argc, char **argv) {
  int top = argc > 1 ? atoi(argv[1]) : 11;   // last level stored as iso classes
  int slow = argc > 2 ? atoi(argv[2]) : 0;   // k>0: for every k-th class also enumerate I directly and compare
  level_t *L = malloc(sizeof(level_t)); lv_init(L, 1, 4);
  L->r[0].nl = 0; L->w[0] = 1; L->cnt = 1;
  printf("level 1 classes 1 a(1)=1\n");
  for (int k = 1; k < top; k++) {
    clock_t t0 = clock();
    level_t *N = malloc(sizeof(level_t)); long hs = 1L << 20;
    lv_init(N, k + 1, hs);
    dst = N; next_ext = 0; leaves = 0;
    for (long i = 0; i < L->cnt; i++) {
      sn = k; snl = L->r[i].nl; memcpy(sl, L->r[i].ln, snl * sizeof(mask_t)); sw = L->w[i]; nch = 0;
      enum_ind(0, 0);
    }
    u128 tot = 0; uint64_t fact = 1; for (int j = 2; j <= k + 1; j++) fact *= j;
    for (long i = 0; i < N->cnt; i++) {
      tot += N->w[i];
      if (fact % N->w[i]) { printf("ERROR: weight does not divide (k+1)!\n"); return 1; }
    }
    printf("level %d classes %ld a(%d)=", k + 1, N->cnt, k + 1); pr128(tot);
    printf("  [extensions %lld, leaves %lld, %.1fs]\n", next_ext, leaves, (double)(clock() - t0) / CLOCKS_PER_SEC);
    fflush(stdout);
    free(L->r); free(L->w); free(L->ht); free(L); L = N;
  }
  // a(top+1) and a(top+2)
  clock_t t0 = clock();
  u128 s1 = 0, s2 = 0;
  for (long i = 0; i < L->cnt; i++) {
    gn = top; gnl = L->r[i].nl; memcpy(gl, L->r[i].ln, gnl * sizeof(mask_t));
    compute_h(gn, gnl, gl);
    s1 += (u128)L->w[i] * h[(1 << gn) - 1];
    u128 f = fast_sumD2(gn, gnl, gl);
    if (slow && i % slow == 0) { sumD2 = 0; nI = 0; ind2(0, 0); if (sumD2 != f) { printf("MISMATCH fast/slow at class %ld\n", i); return 1; } }
    s2 += (u128)L->w[i] * f;
  }
  printf("a(%d)=", top + 1); pr128(s1); printf("\n");
  printf("a(%d)=", top + 2); pr128(s2); printf("  [%.1fs]\n", (double)(clock() - t0) / CLOCKS_PER_SEC);
  return 0;
}
