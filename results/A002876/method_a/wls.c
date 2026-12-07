/* A002876: number of weighted linear spaces of total weight n.
 *
 * a(n) = sum_k sum_{S linear space on k points, up to iso} #(Aut(S)-orbits of
 *        weight vectors (w_1..w_k), w_i >= 1, sum w_i = n).
 *
 * Linear spaces (every pair of points on exactly one line, all lines >= 2 points)
 * are generated point by point: deleting a point from a linear space on k points
 * gives one on k-1 points, so every k-space arises from some (k-1)-space by adding
 * a new point p which is put on a set of pairwise disjoint old lines, and joined
 * by new 2-point lines to all points not covered by those lines.  Isomorphism
 * rejection: a self-written canonical labelling (partition refinement +
 * individualisation, nauty-style automorphism pruning) and a hash set of
 * canonical certificates.  The automorphism generators found during
 * canonical labelling are used to count weight-vector orbits (union-find over
 * compositions).  Independent cross-check (option -x N): canonicalise every
 * weighted space directly (points coloured by weight) and count distinct
 * certificates.
 *
 * usage: wls KMAX NMAX [-x XMAX]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define MAXK 13
#define MAXL 80
typedef unsigned __int128 u128;

typedef struct { int k, nl; uint16_t L[MAXL]; } Space;

static inline uint64_t mix(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

/* ---------------- canonical labelling ---------------- */
static const Space *CS;
static const int *CCOL;
static int CK;
static int plines[MAXK][MAXK]; /* lines through point */
static int npl[MAXK];
static int lsize[MAXL];

#define MAXGENS 20000
static uint8_t gens[MAXGENS][MAXK];
static int ngens;

static uint16_t firstcert[MAXL + MAXK], bestcert[MAXL + MAXK];
static int firstlab[MAXK], bestlab[MAXK];
static int firstpath[MAXK];
static int haveleaf;
static int certlen;
static long leafcount;

static void refine(int *lab, uint8_t *cstart) {
    int k = CK;
    int cellof[MAXK];
    uint64_t sig[MAXK];
    for (;;) {
        int c = 0;
        for (int i = 0; i < k; i++) { if (cstart[i]) c = i; cellof[lab[i]] = c; }
        uint64_t hs[MAXL];
        for (int l = 0; l < CS->nl; l++) {
            uint64_t h = 0; uint16_t m = CS->L[l];
            while (m) { int q = __builtin_ctz(m); m &= m - 1; h += mix(cellof[q] + 1000); }
            hs[l] = h;
        }
        for (int p = 0; p < k; p++) {
            uint64_t s = 0;
            for (int j = 0; j < npl[p]; j++) {
                int l = plines[p][j];
                s += mix(mix(hs[l] - mix(cellof[p] + 1000)) ^ (uint64_t)lsize[l] * 0x1234567ULL);
            }
            sig[p] = s;
        }
        int split = 0;
        int i = 0;
        while (i < k) {
            int j = i + 1;
            while (j < k && !cstart[j]) j++;
            if (j - i > 1) {
                /* insertion sort lab[i..j-1] by sig */
                for (int a = i + 1; a < j; a++) {
                    int x = lab[a]; uint64_t sx = sig[x]; int b = a - 1;
                    while (b >= i && sig[lab[b]] > sx) { lab[b + 1] = lab[b]; b--; }
                    lab[b + 1] = x;
                }
                for (int a = i + 1; a < j; a++)
                    if (sig[lab[a]] != sig[lab[a - 1]]) { cstart[a] = 1; split = 1; }
            }
            i = j;
        }
        if (!split) break;
    }
}

static int cmpu16(const void *a, const void *b) {
    return (int)*(const uint16_t *)a - (int)*(const uint16_t *)b;
}

static void makecert(const int *lab, uint16_t *cert) {
    int inv[MAXK];
    for (int i = 0; i < CK; i++) inv[lab[i]] = i;
    for (int l = 0; l < CS->nl; l++) {
        uint16_t m = CS->L[l], r = 0;
        while (m) { int q = __builtin_ctz(m); m &= m - 1; r |= (uint16_t)(1u << inv[q]); }
        cert[l] = r;
    }
    qsort(cert, CS->nl, sizeof(uint16_t), cmpu16);
    for (int i = 0; i < CK; i++) cert[CS->nl + i] = CCOL ? (uint16_t)CCOL[lab[i]] : 0;
}

static void addgen(const int *from, const int *to) {
    if (ngens >= MAXGENS) { fprintf(stderr, "too many gens\n"); exit(1); }
    for (int i = 0; i < CK; i++) gens[ngens][from[i]] = (uint8_t)to[i];
    ngens++;
}

static int uf[MAXK];
static int ufind(int x) { while (uf[x] != x) { uf[x] = uf[uf[x]]; x = uf[x]; } return x; }

/* returns -1 normally, or a level to jump back to */
static int search(int level, int *lab, uint8_t *cstart, int *prefix, int agree) {
    int k = CK;
    /* find first non-singleton cell */
    int ts = -1, te = -1;
    for (int i = 0; i < k;) {
        int j = i + 1;
        while (j < k && !cstart[j]) j++;
        if (j - i > 1) { ts = i; te = j; break; }
        i = j;
    }
    if (ts < 0) { /* leaf */
        uint16_t cert[MAXL + MAXK];
        makecert(lab, cert);
        leafcount++;
        if (!haveleaf) {
            haveleaf = 1;
            memcpy(firstcert, cert, sizeof(uint16_t) * certlen);
            memcpy(bestcert, cert, sizeof(uint16_t) * certlen);
            memcpy(firstlab, lab, sizeof(int) * k);
            memcpy(bestlab, lab, sizeof(int) * k);
            for (int i = 0; i < level; i++) firstpath[i] = prefix[i];
            return -1;
        }
        int c1 = memcmp(cert, firstcert, sizeof(uint16_t) * certlen);
        if (c1 == 0) { addgen(firstlab, lab); return agree; }
        int c2 = memcmp(cert, bestcert, sizeof(uint16_t) * certlen);
        if (c2 == 0) { addgen(bestlab, lab); return -1; }
        if (c2 < 0) {
            memcpy(bestcert, cert, sizeof(uint16_t) * certlen);
            memcpy(bestlab, lab, sizeof(int) * k);
        }
        return -1;
    }
    int cell[MAXK], cn = te - ts;
    for (int i = 0; i < cn; i++) cell[i] = lab[ts + i];
    int explored[MAXK], ne = 0;
    for (int ci = 0; ci < cn; ci++) {
        int w = cell[ci];
        if (ne > 0) {
            for (int i = 0; i < k; i++) uf[i] = i;
            for (int g = 0; g < ngens; g++) {
                int ok = 1;
                for (int i = 0; i < level; i++) if (gens[g][prefix[i]] != prefix[i]) { ok = 0; break; }
                if (!ok) continue;
                for (int i = 0; i < k; i++) {
                    int a = ufind(i), b = ufind(gens[g][i]);
                    if (a != b) uf[a] = b;
                }
            }
            int skip = 0, rw = ufind(w);
            for (int e = 0; e < ne; e++) if (ufind(explored[e]) == rw) { skip = 1; break; }
            if (skip) continue;
        }
        explored[ne++] = w;
        int nlab[MAXK]; uint8_t ncs[MAXK];
        memcpy(nlab, lab, sizeof(int) * k); memcpy(ncs, cstart, k);
        /* individualise w: move to front of cell */
        int pos = ts; while (nlab[pos] != w) pos++;
        nlab[pos] = nlab[ts]; nlab[ts] = w;
        ncs[ts + 1] = 1;
        refine(nlab, ncs);
        prefix[level] = w;
        int nagree = (agree == level && haveleaf && firstpath[level] == w) ? level + 1 : agree;
        if (!haveleaf) nagree = level + 1;
        int r = search(level + 1, nlab, ncs, prefix, nagree);
        if (r >= 0 && r < level) return r;
    }
    return -1;
}

/* canonical certificate of S (optional colours), automorphism generators into gens[] */
static void canon(const Space *S, const int *col, uint16_t *cert) {
    CS = S; CCOL = col; CK = S->k;
    for (int p = 0; p < CK; p++) npl[p] = 0;
    for (int l = 0; l < S->nl; l++) {
        uint16_t m = S->L[l]; lsize[l] = __builtin_popcount(m);
        while (m) { int q = __builtin_ctz(m); m &= m - 1; plines[q][npl[q]++] = l; }
    }
    certlen = S->nl + CK;
    ngens = 0; haveleaf = 0;
    int lab[MAXK]; uint8_t cs[MAXK];
    for (int i = 0; i < CK; i++) lab[i] = i;
    if (col) { /* sort by colour */
        for (int a = 1; a < CK; a++) {
            int x = lab[a], b = a - 1;
            while (b >= 0 && col[lab[b]] > col[x]) { lab[b + 1] = lab[b]; b--; }
            lab[b + 1] = x;
        }
    }
    for (int i = 0; i < CK; i++) cs[i] = (i == 0) || (col && col[lab[i]] != col[lab[i - 1]]);
    refine(lab, cs);
    int prefix[MAXK];
    search(0, lab, cs, prefix, 0);
    memcpy(cert, bestcert, sizeof(uint16_t) * certlen);
}

/* ---------------- hash set of certificates ---------------- */
typedef struct { int nl; uint16_t L[MAXL]; } Rec;
static Rec *recs; static long nrecs, caprecs;
static long *htab; static long hcap;

static uint64_t hcert(const uint16_t *c, int n) {
    uint64_t h = 1469598103934665603ULL ^ n;
    for (int i = 0; i < n; i++) h = mix(h ^ c[i]);
    return h;
}
static void hreset(void) {
    nrecs = 0;
    if (!htab) { hcap = 1 << 20; htab = malloc(sizeof(long) * hcap); }
    for (long i = 0; i < hcap; i++) htab[i] = -1;
}
static void hgrow(void);
static int hinsert(const uint16_t *c, int nl) {
    if (2 * nrecs >= hcap) hgrow();
    uint64_t h = hcert(c, nl) & (hcap - 1);
    while (htab[h] >= 0) {
        Rec *r = &recs[htab[h]];
        if (r->nl == nl && memcmp(r->L, c, nl * 2) == 0) return 0;
        h = (h + 1) & (hcap - 1);
    }
    if (nrecs >= caprecs) { caprecs = caprecs ? 2 * caprecs : 1024; recs = realloc(recs, sizeof(Rec) * caprecs); }
    recs[nrecs].nl = nl; memcpy(recs[nrecs].L, c, nl * 2);
    htab[h] = nrecs++;
    return 1;
}
static void hgrow(void) {
    hcap *= 2; htab = realloc(htab, sizeof(long) * hcap);
    for (long i = 0; i < hcap; i++) htab[i] = -1;
    for (long r = 0; r < nrecs; r++) {
        uint64_t h = hcert(recs[r].L, recs[r].nl) & (hcap - 1);
        while (htab[h] >= 0) h = (h + 1) & (hcap - 1);
        htab[h] = r;
    }
}

/* ---------------- weight orbit counting ---------------- */
static int NMAX;
static u128 A[64];         /* a(n) via orbit counting */
static long spaces[MAXK + 1];

/* enumerate compositions of n into k positive parts; orbit count under gens */
static int comps[5000][MAXK]; static int ncomp;
static void gencomp(int k, int n, int i, int *cur) {
    if (i == k - 1) { cur[i] = n; memcpy(comps[ncomp++], cur, sizeof(int) * k); return; }
    for (int v = 1; v <= n - (k - 1 - i); v++) { cur[i] = v; gencomp(k, n - v, i + 1, cur); }
}
static long cuf[5000];
static long cfind(long x) { while (cuf[x] != x) { cuf[x] = cuf[cuf[x]]; x = cuf[x]; } return x; }
static long comp_index(int k, int n, const int *c) {
    /* rank of composition in lex order generated by gencomp, via binary search */
    long lo = 0, hi = ncomp - 1;
    while (lo <= hi) {
        long mid = (lo + hi) / 2;
        int r = memcmp(comps[mid], c, 0); r = 0;
        for (int i = 0; i < k; i++) if (comps[mid][i] != c[i]) { r = comps[mid][i] < c[i] ? -1 : 1; break; }
        if (r == 0) return mid;
        if (r < 0) lo = mid + 1; else hi = mid - 1;
    }
    fprintf(stderr, "comp not found\n"); exit(1);
}
static void count_orbits(int k, int ng, uint8_t (*g)[MAXK]) {
    for (int n = k; n <= NMAX; n++) {
        int cur[MAXK]; ncomp = 0;
        gencomp(k, n, 0, cur);
        for (long i = 0; i < ncomp; i++) cuf[i] = i;
        for (int j = 0; j < ng; j++) {
            for (long i = 0; i < ncomp; i++) {
                int img[MAXK];
                for (int p = 0; p < k; p++) img[g[j][p]] = comps[i][p];
                long t = comp_index(k, n, img);
                long a = cfind(i), b = cfind(t);
                if (a != b) cuf[a] = b;
            }
        }
        long orb = 0;
        for (long i = 0; i < ncomp; i++) if (cfind(i) == i) orb++;
        A[n] += orb;
    }
}

/* ---------------- direct weighted cross-check ---------------- */
static int XMAX = 0;
static u128 X[64];
/* per-k we keep a separate small hash set per n: store certs with colours */
typedef struct { int len; uint16_t c[MAXL + MAXK]; } WRec;
static WRec *wr; static long nwr, capwr; static long *wtab; static long wcap;
static void wreset(void) {
    nwr = 0;
    if (!wtab) { wcap = 1 << 22; wtab = malloc(sizeof(long) * wcap); }
    for (long i = 0; i < wcap; i++) wtab[i] = -1;
}
static int winsert(const uint16_t *c, int len) {
    if (2 * nwr >= wcap) { fprintf(stderr, "wtab full\n"); exit(1); }
    uint64_t h = hcert(c, len) & (wcap - 1);
    while (wtab[h] >= 0) {
        WRec *r = &wr[wtab[h]];
        if (r->len == len && memcmp(r->c, c, len * 2) == 0) return 0;
        h = (h + 1) & (wcap - 1);
    }
    if (nwr >= capwr) { capwr = capwr ? 2 * capwr : 1024; wr = realloc(wr, sizeof(WRec) * capwr); }
    wr[nwr].len = len; memcpy(wr[nwr].c, c, len * 2);
    wtab[h] = nwr++;
    return 1;
}

/* ---------------- generation ---------------- */
static Rec *prev; static long nprev;
static int CANAUG = 0, STORE = 1;
#define MAXSIB 200000
static uint16_t (*sib)[MAXL]; static int nsib;

static void extend_subsets(const Rec *P, int k, int idx, uint16_t used, uint16_t chosen_lines_mask_lo, uint64_t chosen) {
    (void)chosen_lines_mask_lo;
    if (idx == P->nl) {
        Space S; S.k = k + 1; S.nl = 0;
        uint16_t np = (uint16_t)(1u << k);
        for (int l = 0; l < P->nl; l++)
            S.L[S.nl++] = (chosen >> l & 1) ? (uint16_t)(P->L[l] | np) : P->L[l];
        for (int q = 0; q < k; q++) if (!(used >> q & 1)) S.L[S.nl++] = (uint16_t)((1u << q) | np);
        uint16_t cert[MAXL + MAXK];
        if (!CANAUG) { canon(&S, NULL, cert); hinsert(cert, S.nl); return; }
        /* canonical augmentation: cheap invariant filter first */
        uint64_t f[MAXK]; int kk = k + 1;
        for (int p = 0; p < kk; p++) f[p] = 0;
        for (int l = 0; l < S.nl; l++) {
            uint16_t m = S.L[l]; uint64_t h = mix(__builtin_popcount(m));
            while (m) { int q = __builtin_ctz(m); m &= m - 1; f[q] += h; }
        }
        uint64_t mf = 0;
        for (int p = 0; p < kk; p++) if (f[p] > mf) mf = f[p];
        if (f[k] != mf) return;
        canon(&S, NULL, cert);
        /* canonical deletion point: max-f point with smallest canonical position */
        int del = -1;
        for (int i = 0; i < kk; i++) if (f[bestlab[i]] == mf) { del = bestlab[i]; break; }
        for (int i = 0; i < kk; i++) uf[i] = i;
        for (int g = 0; g < ngens; g++)
            for (int i = 0; i < kk; i++) { int a = ufind(i), b = ufind(gens[g][i]); if (a != b) uf[a] = b; }
        if (ufind(del) != ufind(k)) return;
        /* accepted: dedupe among siblings of this parent */
        for (int s = 0; s < nsib; s++)
            if (memcmp(sib[s], cert, 2 * S.nl) == 0) return;
        if (nsib >= MAXSIB) { fprintf(stderr, "MAXSIB\n"); exit(1); }
        memcpy(sib[nsib++], cert, 2 * S.nl);
        if (STORE) {
            if (nrecs >= caprecs) { caprecs = caprecs ? 2 * caprecs : 1024; recs = realloc(recs, sizeof(Rec) * caprecs); }
            recs[nrecs].nl = S.nl; memcpy(recs[nrecs].L, cert, 2 * S.nl); nrecs++;
        } else nrecs++;
        return;
    }
    extend_subsets(P, k, idx + 1, used, 0, chosen);
    if (!(P->L[idx] & used))
        extend_subsets(P, k, idx + 1, used | P->L[idx], 0, chosen | (1ULL << idx));
}

static void print128(u128 x) {
    char buf[64]; int i = 63; buf[i] = 0;
    if (x == 0) { printf("0"); return; }
    while (x) { buf[--i] = '0' + (int)(x % 10); x /= 10; }
    printf("%s", buf + i);
}

int main(int argc, char **argv) {
    if (argc < 3) { fprintf(stderr, "usage: wls KMAX NMAX [-x XMAX] [-c] [-n]\n"); return 1; }
    int KMAX = atoi(argv[1]); NMAX = atoi(argv[2]);
    int COUNTONLY = 0;
    for (int a = 3; a < argc; a++) {
        if (!strcmp(argv[a], "-x")) XMAX = atoi(argv[++a]);
        else if (!strcmp(argv[a], "-c")) CANAUG = 1;
        else if (!strcmp(argv[a], "-n")) COUNTONLY = 1; /* last level: count only, no weights */
    }
    sib = malloc(sizeof(*sib) * MAXSIB);
    if (KMAX > 12 || NMAX > 60) { fprintf(stderr, "limits\n"); return 1; }
    clock_t t0 = clock();
    /* k = 1: single point, no lines */
    hreset();
    { uint16_t c[1]; hinsert(c, 0); }
    for (int k = 1; k <= KMAX; k++) {
        if (k > 1) {
            /* build level k from prev (level k-1) */
            hreset(); nrecs = 0;
            STORE = !(CANAUG && k == KMAX && COUNTONLY);
            for (long i = 0; i < nprev; i++) { nsib = 0; extend_subsets(&prev[i], k - 1, 0, 0, 0, 0);
                if (CANAUG && k == KMAX && (i % 10000) == 0) fprintf(stderr, "  parent %ld/%ld found %ld cpu=%.0fs\n", i, nprev, nrecs, (double)(clock() - t0) / CLOCKS_PER_SEC); }
            if (!STORE) { spaces[k] = nrecs; fprintf(stderr, "k=%d spaces=%ld (count only) cpu=%.1fs\n", k, nrecs, (double)(clock() - t0) / CLOCKS_PER_SEC); break; }
        }
        /* take current level */
        free(prev);
        prev = recs; nprev = nrecs; recs = NULL; nrecs = 0; caprecs = 0;
        spaces[k] = nprev;
        long maxgens = 0;
        for (long i = 0; i < nprev; i++) {
            Space S; S.k = k; S.nl = prev[i].nl; memcpy(S.L, prev[i].L, 2 * S.nl);
            uint16_t cert[MAXL + MAXK];
            canon(&S, NULL, cert);
            if (memcmp(cert, S.L, 2 * S.nl) != 0) { fprintf(stderr, "canon not idempotent\n"); return 1; }
            if (ngens > maxgens) maxgens = ngens;
            static uint8_t g2[MAXGENS][MAXK];
            int ng = ngens; memcpy(g2, gens, sizeof(gens[0]) * ng);
            count_orbits(k, ng, g2);
        }
        if (k <= XMAX) {
            for (int n = k; n <= XMAX; n++) {
                wreset();
                int cur[MAXK]; ncomp = 0; gencomp(k, n, 0, cur);
                static int cc[5000][MAXK]; int nc = ncomp; memcpy(cc, comps, sizeof(comps[0]) * nc);
                for (long i = 0; i < nprev; i++) {
                    Space S; S.k = k; S.nl = prev[i].nl; memcpy(S.L, prev[i].L, 2 * S.nl);
                    for (int j = 0; j < nc; j++) {
                        uint16_t cert[MAXL + MAXK];
                        canon(&S, cc[j], cert);
                        winsert(cert, S.nl + k);
                    }
                }
                X[n] += nwr;
            }
        }
        fprintf(stderr, "k=%d spaces=%ld maxgens=%ld cpu=%.1fs\n", k, nprev, maxgens,
                (double)(clock() - t0) / CLOCKS_PER_SEC);
    }
    if (CANAUG && COUNTONLY) A[KMAX] += spaces[KMAX]; /* k = n term: all weights 1, one orbit each */
    printf("# A001200 (linear spaces on k points):");
    for (int k = 1; k <= KMAX; k++) printf(" %ld", spaces[k]);
    printf("\n");
    for (int n = 1; n <= NMAX && n <= KMAX; n++) {
        printf("%d ", n); print128(A[n]);
        if (n <= XMAX) { printf("  check "); print128(X[n]); }
        printf("\n");
    }
    return 0;
}
