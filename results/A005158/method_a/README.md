# A005158 (half-turn symmetric ASMs), method A: transfer-matrix DP

## Method
- `htsasm.c` is a cell-by-cell transfer matrix over the top floor(n/2) rows of the ASM.
  The state is the column partial sums c in {0,1}^n plus the row partial-sum bit s.
  A cell either keeps (c_j,s) or swaps (0,0) and (1,1), which gives entries +1 and -1.
- Even n: the half-turn symmetry closes exactly when c_j + c_{n+1-j} = 1 for all j.
- Odd n: the palindromic middle row is forced to be r_j = 1 - c_j - c_{n+1-j}, and its
  nonzero entries must alternate +1,-1,...,+1.
- Counts are kept mod 2^128 and mod 2^61-1, and CRT in `run.py` combines them
  (modulus ~2^189, larger than every value computed). `run.py` checks each value
  against the OEIS data (n<=12) and against the Robbins/Hasler product formula
  (Kuperberg proved it for even n, Razumov-Stroganov for odd n). Every n=1..27 agrees.
- Memory is 24*2^(n+1) bytes: n=27 uses 6.3 GB, and n=28 would need about 13 GB, so the run stops at 27.

## Commands
    gcc -O2 -march=native -o htsasm htsasm.c
    python3 run.py 27      # calls `nice -n 19 ./htsasm n` for n=1..27, writes terms.txt
Runtime: n<=26 takes about 160 s total, and n=27 takes about 315 s, on one core.
