# A232664: new terms a(16)-a(30)

## Definition
a(n) = number of permutations of 1..n-1 such that no proper partial sum is 0 mod n (offset 1). OEIS data before this work: a(1)-a(15).

## Methods
- **Method A** (`method_a/`): subset DP over prefix sets S of {1..n-1}: f[S] = sum over x in S of f[S\{x}], f[{}] = 1, f[S] = 0 for nonempty proper S with sum(S) = 0 mod n; a(n) = f[full set]. Single-threaded C. Exact unsigned __int128 for n <= 29. For n = 29 and 30 there are also runs mod 2^64 and mod the prime 2^64-59, combined by CRT (crt.py). The modulus is about 2^128, which is larger than 29! >= a(30).
- **Method B** (`method_b/`): written separately. It uses the suffix (complement) formulation: a proper prefix sums to 0 mod n exactly when its complement, a nonempty proper suffix set T, has sum(T) = n(n-1)/2 mod n. A push DP runs over T in increasing integer order, and subset sums come from split 16-bit tables. Counts are taken mod 2^61-1, 2^62-57 and 2^62-87 (primality checked by Miller-Rabin). The value is the CRT of the first two primes. The third prime and the bound a(n) <= (n-1)! are consistency checks. brute.py is an exhaustive check for n <= 10.

## Reproduce
```
cd method_a
gcc -O2 -march=native -o dp dp.c
gcc -O2 -march=native -DMODE=1 -o dp64 dp.c
gcc -O2 -march=native -DMODE=2 -o dpp dp.c
for n in $(seq 1 29); do echo "$n $(nice -n 19 ./dp $n)"; done
for n in 29 30; do echo "$n $(nice -n 19 ./dp64 $n) $(nice -n 19 ./dpp $n)"; done > crt.log
python3 crt.py crt.log

cd ../method_b
gcc -O2 -march=native -o suffixdp suffixdp.c
nice -n 19 python3 brute.py 10
nice -n 19 python3 run.py 1 22
nice -n 19 python3 run.py 23 28
nice -n 19 python3 run.py 29 30
```

## Runtimes (single core, nice 19)
- A: n <= 27 under 1 s each; n = 28 2 s; n = 29 3.7 s (u128); n = 30 about 8 s per modular run.
- B: all three prime runs together took under 1 s for n <= 22, 14 s for n = 28, 31 s for n = 29 and 65 s for n = 30. Peak memory was 4 GB per run at n = 30.

## Known-term check
Both methods reproduce a(1)-a(15) exactly as given in the OEIS data. Method B's brute force also matches for n <= 10.

## Agreement
| n | Method A | Method B | agree |
|---|---|---|---|
| 16 | 533788107264 | 533788107264 | yes |
| 17 | 8976541040640 | 8976541040640 | yes |
| 18 | 142225454868480 | 142225454868480 | yes |
| 19 | 2700504472596480 | 2700504472596480 | yes |
| 20 | 48518367759912960 | 48518367759912960 | yes |
| 21 | 1011586139554498560 | 1011586139554498560 | yes |
| 22 | 20136971574572175360 | 20136971574572175360 | yes |
| 23 | 462550780169809182720 | 462550780169809182720 | yes |
| 24 | 10161187105515213127680 | 10161187105515213127680 | yes |
| 25 | 252970744776986441318400 | 252970744776986441318400 | yes |
| 26 | 6048074217510909314334720 | 6048074217510909314334720 | yes |
| 27 | 163102207769089730908323840 | 163102207769089730908323840 | yes |
| 28 | 4238635766753356785840291840 | 4238635766753356785840291840 | yes |
| 29 | 122516214103049342806944645120 | 122516214103049342806944645120 | yes |
| 30 | 3419865141227089035071646597120 | 3419865141227089035071646597120 | yes |

## Caveats
- a(30) has no exact-integer run. Both methods get it by CRT of modular runs: A uses 2^64 and 2^64-59, B uses two 61/62-bit primes and checks with a third. The moduli are different, and both CRT moduli are larger than 29!, which bounds a(30).
- For a(29), method A's exact u128 value also agrees with its CRT value.
- Both methods use a 2^(n-1) subset DP, so they share the same basic idea and differ in formulation (prefix pull vs suffix push) and arithmetic. They are separate programs, but they are not mathematically different approaches.
- n = 31 was not attempted because of memory limits on a shared machine.
