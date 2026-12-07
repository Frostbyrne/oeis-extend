# A232664 — method A (subset DP)

a(n) = number of permutations of 1..n-1 with no proper prefix sum == 0 (mod n).

Prefix-sum residue depends only on the set of elements used, so
f[S] = sum_{x in S} f[S \ {x}], f[{}] = 1, f[S] = 0 for nonempty proper S with sum(S) == 0 mod n;
a(n) = f[{1..n-1}]. Time O(2^(n-1) (n-1)), memory 17*2^(n-1) bytes (u128) or 9*2^(n-1) bytes (64-bit modes).

Commands (single core):
    gcc -O2 -march=native -o dp dp.c                 # exact unsigned __int128
    gcc -O2 -march=native -DMODE=1 -o dp64 dp.c      # mod 2^64
    gcc -O2 -march=native -DMODE=2 -o dpp dp.c       # mod P = 2^64-59
    for n in $(seq 1 29); do echo "$n $(nice -n 19 ./dp $n)"; done
    for n in 29 30; do echo "$n $(nice -n 19 ./dp64 $n) $(nice -n 19 ./dpp $n)"; done > crt.log
    python3 crt.py crt.log      # CRT reconstruction (modulus ~2^128 > 29! >= a(30))

n=1..15 reproduce the OEIS data exactly. n=29 by CRT agrees with the exact u128 value.
n=30 computed by CRT only (u128 would need ~9 GB). n=31 would need ~9.7 GB RAM; not attempted (shared box).
Runtimes: n=29 u128 3.7 s; n=30 modular runs ~8 s each.
