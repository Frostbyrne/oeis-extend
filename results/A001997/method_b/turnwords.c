/* A001997, method B: orbit counting on TURN WORDS.
 *
 * A wire shape of length n (n>=1) placed on Z^2 up to rotation+translation is
 * exactly a turn word w in {S,L,R}^(n-1) (S = straight, L = left, R = right)
 * whose realisation is a trail (no lattice edge used twice).  Rotations act
 * trivially on turn words, so what remains of the symmetry is the Klein group
 *   V = { id, sigma (swap L<->R = mirror), rho (reverse word),
 *         rho.sigma (reverse+swap = traverse the wire backwards) }.
 * Burnside over V:
 *   a(n) = ( W(n) + Fix(sigma) + Fix(rho) + Fix(rho.sigma) ) / 4
 *   W(n)          = number of valid turn words      (= A006817(n)/4)
 *   Fix(sigma)    = 1 (only the all-S word)
 *   Fix(rho)      = valid palindromic words
 *   Fix(rho.sigma)= valid words with w[i] = swap(w[m-1-i])
 * W(n) by DFS on a vertex-mask board: W = 1 + 2 * #{words whose first non-S
 * letter is L} (mirror symmetry), with the last three steps counted in closed form.
 * Fixed-word counts: enumerate valid half words, mirror them, re-check.
 *
 * Usage: ./turnwords n        prints: n W Fix_rho Fix_rhosigma a(n)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define WID 128
#define ORIGIN (64 + 64 * WID)
static uint8_t M[WID * WID];          /* bit d set: edge from this vertex in dir d used */
static const int OFF[4] = {1, WID, -1, -WID}; /* E N W S ; opposite = d^2 */
static int FREE[16];

#define MARK(v, d)   do { M[v] |= (uint8_t)(1u << (d)); M[(v) + OFF[d]] |= (uint8_t)(1u << ((d) ^ 2)); } while (0)
#define UNMARK(v, d) do { M[v] &= (uint8_t)~(1u << (d)); M[(v) + OFF[d]] &= (uint8_t)~(1u << ((d) ^ 2)); } while (0)

static uint64_t walk(int v, int rem)
{
    unsigned m = M[v];
    if (rem == 0) return 1;
    if (rem == 1) return (uint64_t)FREE[m];
    uint64_t s = 0;
    if (rem == 2) {
        for (int d = 0; d < 4; d++)
            if (!(m & (1u << d))) s += (uint64_t)(FREE[M[v + OFF[d]]] - 1);
        return s;
    }
    if (rem == 3) {
        for (int d = 0; d < 4; d++) {
            if (m & (1u << d)) continue;
            int u = v + OFF[d];
            MARK(v, d);
            unsigned mu = M[u];
            for (int f = 0; f < 4; f++)
                if (!(mu & (1u << f))) s += (uint64_t)(FREE[M[u + OFF[f]]] - 1);
            UNMARK(v, d);
        }
        return s;
    }
    for (int d = 0; d < 4; d++) {
        if (m & (1u << d)) continue;
        MARK(v, d);
        s += walk(v + OFF[d], rem - 1);
        UNMARK(v, d);
    }
    return s;
}

/* W(n): valid turn words of length n-1, i.e. trails with first step E. */
static unsigned __int128 count_words(int n)
{
    memset(M, 0, sizeof M);
    unsigned __int128 tot = 1;            /* all-straight word */
    int v = ORIGIN;
    for (int k = 1; k < n; k++) {         /* S^(k-1) then L: k steps E then N */
        MARK(v, 0); v += OFF[0];
        MARK(v, 1);
        uint64_t c = walk(v + OFF[1], n - k - 1);
        UNMARK(v, 1);
        tot += 2 * (unsigned __int128)c;
    }
    return tot;
}

/* ---- symmetric words ---- */
static int wd[64];   /* turn letters: 0=S, 1=L, 2=R */
static int MLEN;
static uint64_t fix_rho, fix_rhosigma;
static int swp(int t) { return t == 0 ? 0 : 3 - t; }

static int valid_word(const int *w, int m)
{
    static uint8_t B[WID * WID];
    memset(B, 0, sizeof B);
    int v = ORIGIN, d = 0;
    for (int i = 0; i <= m; i++) {
        if (i > 0) d = (w[i - 1] == 0) ? d : (w[i - 1] == 1 ? (d + 1) & 3 : (d + 3) & 3);
        if (B[v] & (1u << d)) return 0;
        B[v] |= (uint8_t)(1u << d);
        B[v + OFF[d]] |= (uint8_t)(1u << (d ^ 2));
        v += OFF[d];
    }
    return 1;
}

/* DFS over the first h letters, with the board tracking the prefix trail. */
static void half(int v, int d, int i, int h)
{
    if (i == h) {
        int w[64];
        for (int j = 0; j < h; j++) w[j] = wd[j];
        /* palindrome */
        int ok = 1;
        for (int j = h; j < MLEN; j++) w[j] = w[MLEN - 1 - j];
        for (int j = 0; j < MLEN; j++) if (w[j] != w[MLEN - 1 - j]) ok = 0;
        if (ok && valid_word(w, MLEN)) fix_rho++;
        ok = 1;
        for (int j = h; j < MLEN; j++) w[j] = swp(w[MLEN - 1 - j]);
        for (int j = 0; j < MLEN; j++) if (w[j] != swp(w[MLEN - 1 - j])) ok = 0;
        if (ok && valid_word(w, MLEN)) fix_rhosigma++;
        return;
    }
    for (int t = 0; t < 3; t++) {
        int nd = t == 0 ? d : (t == 1 ? (d + 1) & 3 : (d + 3) & 3);
        if (M[v] & (1u << nd)) continue;
        wd[i] = t;
        MARK(v, nd);
        half(v + OFF[nd], nd, i + 1, h);
        UNMARK(v, nd);
    }
}

static void pr(unsigned __int128 x)
{
    char b[50]; int i = 49; b[i] = 0;
    if (!x) { putchar('0'); return; }
    while (x) { b[--i] = (char)('0' + (int)(x % 10)); x /= 10; }
    fputs(b + i, stdout);
}

int main(int argc, char **argv)
{
    if (argc < 2) return 1;
    int n = atoi(argv[1]);
    if (n < 0 || n > 40) return 1;
    for (int i = 0; i < 16; i++) FREE[i] = 4 - __builtin_popcount(i);
    if (n == 0) { printf("0 1 1 1 1\n"); return 0; }
    MLEN = n - 1;
    int h = (MLEN + 1) / 2;
    memset(M, 0, sizeof M);
    MARK(ORIGIN, 0);                       /* first step E */
    fix_rho = fix_rhosigma = 0;
    half(ORIGIN + OFF[0], 0, 0, h);
    unsigned __int128 W = count_words(n);
    unsigned __int128 S = W + 1 + fix_rho + fix_rhosigma;
    printf("%d ", n); pr(W); printf(" %llu %llu ", (unsigned long long)fix_rho,
                                     (unsigned long long)fix_rhosigma);
    if (S % 4) printf("NONINTEGER\n"); else { pr(S / 4); putchar('\n'); }
    return 0;
}
