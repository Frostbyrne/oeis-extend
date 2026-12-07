# A232664 method B

Suffix-formulation push DP with modular arithmetic plus CRT, written independently of method A.

* A proper prefix of a permutation of {1..n-1} sums to 0 mod n exactly when its complement
  (a nonempty proper suffix set T) satisfies sum(T) = tot mod n, where tot = n(n-1)/2 mod n.
* h[T] counts orderings of the tail set T. Every suffix set U met along the way must avoid
  sum(U) = tot. The DP pushes h[T] into h[T|x], visiting T in increasing integer order.
  Subset sums come from split 16-bit lookup tables.
* Counts are reduced mod three primes: 2^61-1, 2^62-57, 2^62-87. The value comes from CRT
  over the first two primes. The third prime must agree, and the result must be <= (n-1)!.
* brute.py is an exhaustive itertools check for n <= 10.

Commands:

    gcc -O2 -march=native -o suffixdp suffixdp.c
    nice -n 19 python3 brute.py 10
    nice -n 19 python3 run.py 1 22
    nice -n 19 python3 run.py 23 28
    nice -n 19 python3 run.py 29 30     # n=30 needs 4 GB RAM per run; about 65 s total

Results: n=1..15 match all OEIS terms; the new terms for n=16..30 are in terms.txt.
