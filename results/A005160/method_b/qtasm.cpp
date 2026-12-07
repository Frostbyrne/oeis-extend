// A005160 method B (C++): count quarter-turn-invariant n x n ASMs by a transfer matrix
// over height functions on concentric square rings (same model as ring.py / frontier.py).
//
// Height function h on (n+1)x(n+1) points, boundary h(i,0)=i, h(0,j)=j, h(n,j)=n-j, h(i,n)=n-i,
// neighbours differ by +-1. Quarter-turn invariance: h(j,n-i) = n - h(i,j).
// Ring k (side s=n-2k) is determined by its quarter q[0..s-1] = h(k,k..n-k-1).
// Transfer ring k -> k+1 cell by cell; a state is a sequence of L values encoded as
// 8-bit absolute value of slot 0 + 2-bit difference codes for slots 1..L-1.
// Counts are exact multi-limb unsigned integers (W x 64 bits) with overflow detection.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <algorithm>
#include <string>
typedef unsigned __int128 u128;

template <int W> struct Entry { u128 key; uint64_t c[W]; };

static inline int getcode(u128 k, int slot) { return (int)((k >> (8 + 2 * (slot - 1))) & 3); }
static inline u128 setcode(u128 k, int slot, int code) {
    int sh = 8 + 2 * (slot - 1);
    k &= ~((u128)3 << sh);
    return k | ((u128)code << sh);
}
// diff from code: odd diffs {-1,+1} -> codes {0,1}; even diffs {-2,0,2} -> codes {0,1,2}
static inline int dodd(int c) { return 2 * c - 1; }
static inline int deven(int c) { return 2 * c - 2; }
static inline int codd(int d) { return (d + 1) >> 1; }
static inline int ceven(int d) { return (d + 2) >> 1; }

template <int W> static bool addto(uint64_t *a, const uint64_t *b) {
    unsigned __int128 carry = 0;
    for (int i = 0; i < W; i++) {
        carry += (unsigned __int128)a[i] + b[i];
        a[i] = (uint64_t)carry;
        carry >>= 64;
    }
    return carry == 0;
}

static std::string tostr(std::vector<uint64_t> v) {  // little-endian limbs -> decimal
    std::string s;
    auto iszero = [&]() { for (auto x : v) if (x) return false; return true; };
    if (iszero()) return "0";
    while (!iszero()) {
        unsigned __int128 r = 0;
        for (int i = (int)v.size() - 1; i >= 0; i--) {
            unsigned __int128 cur = (r << 64) | v[i];
            v[i] = (uint64_t)(cur / 10);
            r = cur % 10;
        }
        s.push_back('0' + (int)r);
    }
    std::reverse(s.begin(), s.end());
    return s;
}

static size_t peak = 0;

template <int W> static void merge(std::vector<Entry<W>> &v) {
    std::sort(v.begin(), v.end(), [](const Entry<W> &a, const Entry<W> &b) { return a.key < b.key; });
    size_t o = 0;
    for (size_t i = 0; i < v.size(); i++) {
        if (o > 0 && v[o - 1].key == v[i].key) {
            if (!addto<W>(v[o - 1].c, v[i].c)) { fprintf(stderr, "OVERFLOW W=%d\n", W); exit(3); }
        } else v[o++] = v[i];
    }
    v.resize(o);
    if (o > peak) peak = o;
}

template <int W> std::string count(int n) {
    typedef Entry<W> E;
    std::vector<E> cur, nxt;
    {   // ring 0: q[i] = i
        E e{}; e.key = 0;
        for (int i = 1; i < n; i++) e.key = setcode(e.key, i, codd(1));
        e.c[0] = 1;
        cur.push_back(e);
    }
    int k = 0;
    std::vector<int> val(n + 2);
    while (true) {
        int s = n - 2 * k;
        if (s == 1) break;
        if (s == 2) {
            int c = n / 2;
            std::vector<E> f;
            if (((c - n) & 1) == 0)
                for (auto &e : cur) {
                    int q1 = (int)(e.key & 255) + dodd(getcode(e.key, 1));
                    if (abs(q1 - c) == 1) f.push_back(e);
                }
            cur.swap(f);
            break;
        }
        int L = s - 2;
        // t = 0
        nxt.clear();
        for (auto &e : cur) {
            val[0] = (int)(e.key & 255);
            for (int i = 1; i < s; i++) val[i] = val[i - 1] + dodd(getcode(e.key, i));
            for (int sg = -1; sg <= 1; sg += 2) {
                int x = val[1] + sg;
                if (abs(val[s - 1] - (n - x)) != 1) continue;
                E o; o.key = (u128)x;
                if (L >= 2) {
                    o.key = setcode(o.key, 1, ceven(val[2] - x));
                    for (int i = 2; i < L; i++) o.key = setcode(o.key, i, codd(val[i + 1] - val[i]));
                }
                for (int w = 0; w < W; w++) o.c[w] = e.c[w];
                nxt.push_back(o);
            }
        }
        merge<W>(nxt); cur.swap(nxt);
        for (int t = 1; t < L; t++) {
            nxt.clear();
            for (auto &e : cur) {
                int d = deven(getcode(e.key, t));  // old[t+1] - new[t-1]
                for (int sg = -1; sg <= 1; sg += 2) {
                    int ex = d + sg;  // x - new[t-1]
                    if (ex != 1 && ex != -1) continue;
                    E o = e;
                    o.key = setcode(o.key, t, codd(ex));
                    if (t + 1 < L) {
                        int f = dodd(getcode(e.key, t + 1));  // old[t+2]-old[t+1]
                        o.key = setcode(o.key, t + 1, ceven(f - sg));
                    }
                    nxt.push_back(o);
                }
            }
            merge<W>(nxt); cur.swap(nxt);
        }
        // closure
        nxt.clear();
        for (auto &e : cur) {
            int v0 = (int)(e.key & 255), v = v0;
            for (int i = 1; i < L; i++) v += dodd(getcode(e.key, i));
            if (abs(v - (n - v0)) == 1) nxt.push_back(e);
        }
        cur.swap(nxt);
        k++;
    }
    std::vector<uint64_t> tot(W, 0);
    for (auto &e : cur)
        if (!addto<W>(tot.data(), e.c)) { fprintf(stderr, "OVERFLOW total\n"); exit(3); }
    return tostr(tot);
}

int main(int argc, char **argv) {
    int lo = atoi(argv[1]), hi = atoi(argv[2]);
    for (int n = lo; n <= hi; n++) {
        if (n > 62) { fprintf(stderr, "n too large for key\n"); return 1; }
        // a(n) has about 0.094*n^2 bits; overflow is detected and aborts, so this is only a size heuristic
        double bits = 0.1 * n * n + 32;
        std::string r;
        peak = 0;
        if (bits <= 128) r = count<2>(n);
        else if (bits <= 256) r = count<4>(n);
        else if (bits <= 320) r = count<5>(n);
        else if (bits <= 384) r = count<6>(n);
        else r = count<8>(n);
        printf("%d %s\n", n, r.c_str());
        fflush(stdout);
        fprintf(stderr, "# n=%d peak_states=%zu\n", n, peak);
    }
}
