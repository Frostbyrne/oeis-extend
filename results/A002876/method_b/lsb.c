/*
 * A002876 method B: weighted linear spaces.
 *
 * A linear space on k points is identified with the set of its "long" lines
 * (size >= 3), which pairwise meet in at most one point; every uncovered pair
 * is a 2-point line.  Spaces are generated LINE BY LINE (not point by point)
 * by McKay canonical augmentation: a child Y = X + e (new long line e) is
 * accepted iff e lies in the Aut(Y)-orbit of the canonically chosen line m(Y).
 * Canonical labelling: own individualisation/refinement search on the
 * point/line incidence structure; the only pruning is by "twin" points
 * (free points, or degree-1 points on a common line, with equal colour),
 * whose transpositions are automorphisms.  Automorphism group generators =
 * twin transpositions + leaf automorphisms found in the (otherwise full) search.
 *
 * Weighted counting: for every space on k points and every composition w of n
 * into k positive parts, the space is canonically labelled with w as vertex
 * colours; distinct certificates per space are counted (direct orbit count,
 * no Burnside, no union-find over compositions).
 *
 * usage: lsb K NMAX     (counts spaces on K points, and W(K,n) for n=K..NMAX)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAXK 12
#define MAXE 40
#define MAXG 4096

typedef uint32_t mask_t;
static int K, NMAX;

static inline uint64_t mix(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

/* ---------------- canonical labelling ---------------- */
typedef struct {
    int k, ne;
    mask_t E[MAXE];
    int col0[MAXK];
    int twin[MAXK];          /* twin class id, -1 if none */
    /* results */
    int have;
    uint32_t best[MAXK + MAXE];
    int bestpos[MAXK], bestinv[MAXK];
    int ngens;
    uint8_t (*gens)[MAXK];
    int want_gens;
} canon_t;

static int rank_compress(int k, int *c, const uint64_t *h) {
    /* new colour = rank of (c[v], h[v]) */
    int idx[MAXK];
    for (int i = 0; i < k; i++) idx[i] = i;
    for (int i = 1; i < k; i++) {
        int x = idx[i], j = i - 1;
        while (j >= 0 && (c[idx[j]] > c[x] || (c[idx[j]] == c[x] && h[idx[j]] > h[x]))) {
            idx[j + 1] = idx[j];
            j--;
        }
        idx[j + 1] = x;
    }
    int nc[MAXK], r = 0;
    for (int i = 0; i < k; i++) {
        if (i > 0 && (c[idx[i]] != c[idx[i - 1]] || h[idx[i]] != h[idx[i - 1]])) r++;
        nc[idx[i]] = r;
    }
    memcpy(c, nc, sizeof(int) * k);
    return r + 1;
}

static int refine(canon_t *C, int *c, int ncls) {
    int k = C->k, ne = C->ne;
    uint64_t h[MAXK], hl[MAXE];
    for (;;) {
        for (int i = 0; i < ne; i++) {
            uint64_t s = 0;
            mask_t m = C->E[i];
            while (m) { int v = __builtin_ctz(m); m &= m - 1; s += mix((uint64_t)c[v] + 1000003ULL); }
            hl[i] = mix(s ^ 0x1234567ULL);
        }
        for (int v = 0; v < k; v++) h[v] = 0;
        for (int i = 0; i < ne; i++) {
            mask_t m = C->E[i];
            uint64_t t = mix(hl[i] + 77);
            while (m) { int v = __builtin_ctz(m); m &= m - 1; h[v] += t; }
        }
        int n2 = rank_compress(k, c, h);
        if (n2 == ncls) return n2;
        ncls = n2;
        if (ncls == k) return ncls;
    }
}

static int cmpu32(const void *a, const void *b) {
    uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b;
    return x < y ? -1 : x > y;
}

static void leaf(canon_t *C, const int *pos) {
    int k = C->k, ne = C->ne;
    uint32_t cert[MAXK + MAXE];
    int inv[MAXK];
    for (int v = 0; v < k; v++) inv[pos[v]] = v;
    for (int i = 0; i < k; i++) cert[i] = (uint32_t)C->col0[inv[i]];
    for (int i = 0; i < ne; i++) {
        mask_t m = C->E[i], r = 0;
        while (m) { int v = __builtin_ctz(m); m &= m - 1; r |= 1u << pos[v]; }
        cert[k + i] = r;
    }
    qsort(cert + k, ne, sizeof(uint32_t), cmpu32);
    int n = k + ne;
    if (!C->have) {
        memcpy(C->best, cert, n * 4);
        memcpy(C->bestpos, pos, k * sizeof(int));
        memcpy(C->bestinv, inv, k * sizeof(int));
        C->have = 1;
        return;
    }
    int d = memcmp(cert, C->best, 0); (void)d;
    int cmp = 0;
    for (int i = 0; i < n; i++) if (cert[i] != C->best[i]) { cmp = cert[i] < C->best[i] ? -1 : 1; break; }
    if (cmp < 0) {
        memcpy(C->best, cert, n * 4);
        memcpy(C->bestpos, pos, k * sizeof(int));
        memcpy(C->bestinv, inv, k * sizeof(int));
    } else if (cmp == 0 && C->want_gens) {
        if (C->ngens >= MAXG) { fprintf(stderr, "too many generators\n"); exit(2); }
        int id = 1;
        for (int v = 0; v < k; v++) {
            int g = C->bestinv[pos[v]];
            C->gens[C->ngens][v] = (uint8_t)g;
            if (g != v) id = 0;
        }
        if (!id) C->ngens++;
    }
}

static void search(canon_t *C, const int *c, int ncls) {
    int k = C->k;
    if (ncls == k) { leaf(C, c); return; }
    /* target cell: smallest colour class of size > 1 */
    int cnt[MAXK] = {0};
    for (int v = 0; v < k; v++) cnt[c[v]]++;
    int tc = -1;
    for (int x = 0; x < ncls; x++) if (cnt[x] > 1) { tc = x; break; }
    int tried_twin[MAXK + 1];
    int ntt = 0;
    for (int v = 0; v < k; v++) {
        if (c[v] != tc) continue;
        if (C->twin[v] >= 0) {
            int skip = 0;
            for (int j = 0; j < ntt; j++) if (tried_twin[j] == C->twin[v]) { skip = 1; break; }
            if (skip) continue;
            tried_twin[ntt++] = C->twin[v];
        }
        int c2[MAXK];
        uint64_t h[MAXK];
        for (int u = 0; u < k; u++) { c2[u] = c[u]; h[u] = (u == v) ? 0 : 1; }
        int n2 = rank_compress(k, c2, h);
        n2 = refine(C, c2, n2);
        search(C, c2, n2);
    }
}

/* run canonical labelling of C (E, ne, k, col0 filled) */
static void canon_run(canon_t *C) {
    int k = C->k, ne = C->ne;
    /* twins */
    int deg[MAXK] = {0}, line1[MAXK];
    for (int v = 0; v < k; v++) line1[v] = -1;
    for (int i = 0; i < ne; i++) {
        mask_t m = C->E[i];
        while (m) { int v = __builtin_ctz(m); m &= m - 1; deg[v]++; line1[v] = i; }
    }
    int ntw = 0;
    for (int v = 0; v < k; v++) C->twin[v] = -1;
    for (int v = 0; v < k; v++) {
        if (C->twin[v] >= 0 || deg[v] > 1) continue;
        int found = 0;
        for (int u = v + 1; u < k; u++) {
            if (C->twin[u] >= 0 || deg[u] != deg[v] || C->col0[u] != C->col0[v]) continue;
            if (deg[v] == 1 && line1[u] != line1[v]) continue;
            if (!found) { C->twin[v] = ntw; found = 1; }
            C->twin[u] = ntw;
        }
        if (found) ntw++;
    }
    C->have = 0;
    C->ngens = 0;
    if (C->want_gens) {
        /* twin transpositions (consecutive within class) */
        for (int t = 0; t < ntw; t++) {
            int prev = -1;
            for (int v = 0; v < k; v++) if (C->twin[v] == t) {
                if (prev >= 0) {
                    if (C->ngens >= MAXG) { fprintf(stderr, "too many generators\n"); exit(2); }
                    for (int u = 0; u < k; u++) C->gens[C->ngens][u] = (uint8_t)u;
                    C->gens[C->ngens][v] = (uint8_t)prev;
                    C->gens[C->ngens][prev] = (uint8_t)v;
                    C->ngens++;
                }
                prev = v;
            }
        }
    }
    int c[MAXK];
    uint64_t h[MAXK];
    for (int v = 0; v < k; v++) { c[v] = 0; h[v] = (uint64_t)C->col0[v]; }
    int n = rank_compress(k, c, h);
    n = refine(C, c, n);
    search(C, c, n);
}

/* ---------------- generation by line augmentation ---------------- */
static uint64_t count_spaces;
static uint64_t W[MAXK + 2][64]; /* W[k][n] */
static int midx[1 << MAXK];

static inline mask_t applyp(const uint8_t *g, mask_t m) {
    mask_t r = 0;
    while (m) { int v = __builtin_ctz(m); m &= m - 1; r |= 1u << g[v]; }
    return r;
}

static int ufind(int *p, int x) { while (p[x] != x) { p[x] = p[p[x]]; x = p[x]; } return x; }

/* candidate cliques of size >= 3 in uncovered-pair graph */
static mask_t cand[1 << MAXK];
static int ncand;
static void cliques(const mask_t *adj, mask_t cl, int sz, mask_t P) {
    if (sz >= 3) cand[ncand++] = cl;
    while (P) {
        int v = __builtin_ctz(P);
        P &= P - 1;
        cliques(adj, cl | (1u << v), sz + 1, P & adj[v]);
    }
}

static uint32_t *certbuf;
static size_t certcap;

static int cmpcert_len;
static int cmpcert(const void *a, const void *b) {
    return memcmp(a, b, cmpcert_len * 4);
}

static void weighted(int k, int ne, const mask_t *E) {
    static canon_t Cw;
    Cw.k = k; Cw.ne = ne; memcpy(Cw.E, E, ne * sizeof(mask_t)); Cw.want_gens = 0;
    int L = k + ne;
    for (int n = k; n <= NMAX; n++) {
        /* enumerate compositions of n into k positive parts */
        int w[MAXK];
        for (int i = 0; i < k; i++) w[i] = 1;
        w[k - 1] = n - (k - 1);
        size_t cnt = 0;
        for (;;) {
            for (int i = 0; i < k; i++) Cw.col0[i] = w[i];
            canon_run(&Cw);
            if ((cnt + 1) * L > certcap) {
                certcap = (cnt + 1) * L * 2 + 1024;
                certbuf = realloc(certbuf, certcap * 4);
            }
            /* make certificate big-endian-ish for memcmp: store as is; memcmp on
               uint32 equality is all we need after sort (distinct count) */
            memcpy(certbuf + cnt * L, Cw.best, L * 4);
            cnt++;
            /* next composition: lexicographic over w[0..k-2], last part = rest */
            int i = k - 2;
            if (i < 0) break;
            int rest;
            for (;;) {
                w[i]++;
                int s = 0;
                for (int j = 0; j <= i; j++) s += w[j];
                rest = n - s - (k - 2 - i);
                if (rest >= 1) break;
                w[i] = 1;
                i--;
                if (i < 0) break;
            }
            if (i < 0) break;
            for (int j = i + 1; j < k - 1; j++) w[j] = 1;
            w[k - 1] = rest;
        }
        cmpcert_len = L;
        qsort(certbuf, cnt, L * 4, cmpcert);
        uint64_t d = 0;
        for (size_t j = 0; j < cnt; j++)
            if (j == 0 || memcmp(certbuf + j * L, certbuf + (j - 1) * L, L * 4)) d++;
        W[k][n] += d;
    }
}

static uint32_t edge_inv(int k, int ne, const mask_t *E, int i) {
    int deg[MAXK] = {0}, ssz[MAXK] = {0};
    for (int j = 0; j < ne; j++) {
        mask_t m = E[j];
        int s = __builtin_popcount(m);
        while (m) { int v = __builtin_ctz(m); m &= m - 1; deg[v]++; ssz[v] += s; }
    }
    (void)k;
    uint32_t a = 0, b = 0;
    mask_t m = E[i];
    while (m) { int v = __builtin_ctz(m); m &= m - 1; a += deg[v] * deg[v]; b += ssz[v]; }
    return ((uint32_t)__builtin_popcount(E[i]) << 24) | (a << 12) | b;
}

typedef struct { uint8_t g[MAXG][MAXK]; } genstore_t;
static genstore_t *GS; /* one per depth */
static canon_t *CS;    /* one per depth */

static void expand(int depth, int ne, mask_t *E, int have_gens) {
    int k = K;
    count_spaces++;
    if (K < NMAX || K < 12) weighted(k, ne, E);
    else W[k][k]++;
    mask_t adj[MAXK];
    for (int v = 0; v < k; v++) adj[v] = ((1u << k) - 1) & ~(1u << v);
    for (int i = 0; i < ne; i++) {
        mask_t m = E[i];
        while (m) { int v = __builtin_ctz(m); m &= m - 1; adj[v] &= ~m; }
    }
    ncand = 0;
    cliques(adj, 0, 0, (1u << k) - 1);
    if (ncand == 0) return;
    int nc = ncand;
    mask_t *cd = malloc(nc * sizeof(mask_t));
    memcpy(cd, cand, nc * sizeof(mask_t));
    canon_t *C = &CS[depth];
    if (!have_gens) {
        C->k = k; C->ne = ne; memcpy(C->E, E, ne * sizeof(mask_t));
        for (int v = 0; v < k; v++) C->col0[v] = 0;
        C->gens = GS[depth].g; C->want_gens = 1;
        canon_run(C);
    }
    int *par = malloc(nc * sizeof(int));
    for (int i = 0; i < nc; i++) { par[i] = i; midx[cd[i]] = i; }
    for (int g = 0; g < C->ngens; g++) {
        for (int i = 0; i < nc; i++) {
            mask_t im = applyp(C->gens[g], cd[i]);
            int j = midx[im];
            int a = ufind(par, i), b = ufind(par, j);
            if (a != b) par[a > b ? a : b] = a < b ? a : b;
        }
    }
    mask_t NE[MAXE];
    memcpy(NE, E, ne * sizeof(mask_t));
    for (int i = 0; i < nc; i++) {
        if (ufind(par, i) != i) continue;
        mask_t e = cd[i];
        NE[ne] = e;
        int n1 = ne + 1;
        uint32_t fe = edge_inv(k, n1, NE, ne), fmax = 0;
        int nmax = 0, reject = 0;
        for (int j = 0; j < n1; j++) {
            uint32_t f = (j == ne) ? fe : edge_inv(k, n1, NE, j);
            if (f > fe) { reject = 1; break; }
            if (f == fe) nmax++;
            (void)fmax;
        }
        if (reject) continue;
        if (nmax == 1) {
            expand(depth + 1, n1, NE, 0);
            continue;
        }
        canon_t *D = &CS[depth + 1];
        D->k = k; D->ne = n1; memcpy(D->E, NE, n1 * sizeof(mask_t));
        for (int v = 0; v < k; v++) D->col0[v] = 0;
        D->gens = GS[depth + 1].g; D->want_gens = 1;
        canon_run(D);
        /* m(Y): among max-invariant edges, smallest canonical image */
        int mi = -1;
        mask_t mimg = 0;
        for (int j = 0; j < n1; j++) {
            if (edge_inv(k, n1, NE, j) != fe) continue;
            mask_t r = 0, m = NE[j];
            while (m) { int v = __builtin_ctz(m); m &= m - 1; r |= 1u << D->bestpos[v]; }
            if (mi < 0 || r < mimg) { mi = j; mimg = r; }
        }
        /* is e in Aut(Y)-orbit of NE[mi]? */
        int accept = (mi == ne);
        if (!accept) {
            mask_t orb[MAXE];
            int no = 0;
            orb[no++] = NE[mi];
            for (int q = 0; q < no && !accept; q++) {
                for (int g = 0; g < D->ngens; g++) {
                    mask_t im = applyp(D->gens[g], orb[q]);
                    int seen = 0;
                    for (int t = 0; t < no; t++) if (orb[t] == im) { seen = 1; break; }
                    if (!seen) { orb[no++] = im; if (im == e) { accept = 1; break; } }
                }
            }
        }
        if (accept) expand(depth + 1, n1, NE, 1);
    }
    free(par);
    free(cd);
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: %s K NMAX\n", argv[0]); return 1; }
    K = atoi(argv[1]);
    NMAX = atoi(argv[2]);
    if (K < 1 || K > MAXK || NMAX < K || NMAX > 60) { fprintf(stderr, "bad args\n"); return 1; }
    GS = malloc(sizeof(genstore_t) * (MAXE + 2));
    CS = calloc(MAXE + 2, sizeof(canon_t));
    mask_t E[MAXE];
    expand(0, 0, E, 0);
    printf("K %d spaces %llu\n", K, (unsigned long long)count_spaces);
    for (int n = K; n <= NMAX; n++) printf("W %d %d %llu\n", K, n, (unsigned long long)W[K][n]);
    return 0;
}
