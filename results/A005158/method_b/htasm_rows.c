/* Method B: row-at-a-time monotone-triangle DP for half-turn symmetric ASMs.
 * State after k rows = k-subset S_k of columns whose column partial sum is 1
 * (row k of the monotone triangle).  Successors S_{k+1} are enumerated
 * explicitly via the interlacing condition
 *   s'_1 <= s_1 <= s'_2 <= s_2 <= ... <= s_k <= s'_{k+1},  s' strictly increasing.
 * Closure (R(S) = reverse of S, i.e. j -> n-1-j; comp = complement):
 *   n = 2m   : count S_m with S_m == comp(R(S_m))
 *   n = 2m+1 : count S_m such that T = comp(R(S_m)) (size m+1) interlaces S_m.
 * Counts are exact 192-bit unsigned integers (3x64-bit limbs with carry),
 * with an abort on overflow of the top limb. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef struct { uint64_t w[3]; } u192;
static void add192(u192 *a, const u192 *b) {
    unsigned __int128 t = (unsigned __int128)a->w[0] + b->w[0];
    a->w[0] = (uint64_t)t;
    t = (unsigned __int128)a->w[1] + b->w[1] + (uint64_t)(t >> 64);
    a->w[1] = (uint64_t)t;
    t = (unsigned __int128)a->w[2] + b->w[2] + (uint64_t)(t >> 64);
    a->w[2] = (uint64_t)t;
    if (t >> 64) { fprintf(stderr, "overflow\n"); exit(2); }
}
static int iszero(const u192 *a) { return !(a->w[0] | a->w[1] | a->w[2]); }
static void print192(u192 a) {
    char buf[80]; int p = 79; buf[p] = 0;
    if (iszero(&a)) { printf("0"); return; }
    while (!iszero(&a)) {   /* divide by 10 */
        unsigned __int128 r = 0;
        for (int i = 2; i >= 0; i--) {
            unsigned __int128 cur = (r << 64) | a.w[i];
            a.w[i] = (uint64_t)(cur / 10); r = cur % 10;
        }
        buf[--p] = '0' + (int)r;
    }
    printf("%s", buf + p);
}

static int n, k;
static int s[64];
static u192 *cur, *nxt;
static u192 val;

/* choose s'_i for i = idx (0-based, 0..k), lo = minimum allowed column */
static void gen(int idx, int lo, uint32_t mask) {
    if (idx == k + 1) { add192(&nxt[mask], &val); return; }
    int a = (idx == 0) ? 0 : s[idx - 1];
    int b = (idx == k) ? n - 1 : s[idx];
    if (a < lo) a = lo;
    for (int c = a; c <= b; c++) gen(idx + 1, c + 1, mask | (1u << c));
}

static uint32_t revcomp(uint32_t S) {
    uint32_t R = 0;
    for (int j = 0; j < n; j++) if (!((S >> j) & 1)) R |= 1u << (n - 1 - j);
    return R;
}
/* does T (size |S|+1) interlace S ? */
static int interlaces(uint32_t S, uint32_t T) {
    int sa[64], ta[64], ks = 0, kt = 0;
    for (int j = 0; j < n; j++) { if ((S >> j) & 1) sa[ks++] = j; if ((T >> j) & 1) ta[kt++] = j; }
    if (kt != ks + 1) return 0;
    for (int i = 0; i < ks; i++) if (!(ta[i] <= sa[i] && sa[i] <= ta[i + 1])) return 0;
    return 1;
}

int main(int argc, char **argv) {
    n = atoi(argv[1]);
    if (n < 1 || n > 30) return 1;
    int m = n / 2;
    size_t N = (size_t)1 << n;
    cur = calloc(N, sizeof(u192)); nxt = calloc(N, sizeof(u192));
    if (!cur || !nxt) { fprintf(stderr, "oom\n"); return 1; }
    cur[0].w[0] = 1;
    for (k = 0; k < m; k++) {
        memset(nxt, 0, N * sizeof(u192));
        for (uint32_t S = 0; S < N; S++) {
            if (iszero(&cur[S])) continue;
            if (__builtin_popcount(S) != k) continue;
            val = cur[S];
            int t = 0;
            for (int j = 0; j < n; j++) if ((S >> j) & 1) s[t++] = j;
            gen(0, 0, 0);
        }
        u192 *tmp = cur; cur = nxt; nxt = tmp;
    }
    u192 tot = {{0, 0, 0}};
    for (uint32_t S = 0; S < N; S++) {
        if (iszero(&cur[S])) continue;
        uint32_t T = revcomp(S);
        if (n % 2 == 0) { if (T == S) add192(&tot, &cur[S]); }
        else if (interlaces(S, T)) add192(&tot, &cur[S]);
    }
    printf("%d ", n); print192(tot); printf("\n");
    return 0;
}
