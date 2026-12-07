# A001997 method B: Burnside over the Klein group acting on turn words

A wire of length n >= 1, up to rotation and translation, is a turn word
w in {S,L,R}^(n-1) whose lattice realisation is a trail (no edge used twice).
Rotations act trivially on turn words. The remaining symmetries form the Klein
four-group {id, sigma = swap L/R (mirror), rho = reverse, rho.sigma = traverse
backwards}. So

    a(n) = (W(n) + 1 + Fix_rho(n) + Fix_rhosigma(n)) / 4,   a(0) = 1,

where W(n) is the number of valid turn words (so A006817(n) = 4 W(n)). Only the
all-S word is sigma-fixed. Fix_rho counts valid palindromes, and Fix_rhosigma
counts valid words with w[i] = swap(w[m-1-i]).

* W(n) is computed by DFS over a 128x128 board with a per-vertex 4-bit
  used-edge mask, using W = 1 + 2 * #(words whose first non-S letter is L).
  The last three steps are evaluated in closed form.
* The fixed-word counts come from a DFS over valid half words, which are then
  mirrored or swap-mirrored and re-validated on a fresh board.
* `brute.py` is a separate check that does not use turn words or Burnside. It
  enumerates all 4^n walks, keeps the trails, and canonicalises the point
  sequence under the 8 square symmetries, both directions and translation.
  It agrees with turnwords.c for n <= 10, both for 4W = A006817 and for a(n).

Commands (single core, nice 19):

    gcc -O3 -march=native -o turnwords turnwords.c
    nice -n 19 python3 brute.py 10
    for n in $(seq 0 28); do /usr/bin/time -f "time_n$n %e s" nice -n 19 ./turnwords $n; done > run_0_28.txt 2>&1
    /usr/bin/time -f "time_n29 %e s" timeout 4440 nice -n 19 ./turnwords 29 > run_29.txt 2>&1
    cat run_0_28.txt run_29.txt > run_all.txt
    python3 check.py run_all.txt       # compares with the OEIS data and writes terms.txt

Timings on one core: n=26 262 s, n=27 705 s, n=28 1223 s, n=29 3189 s.

Output columns of turnwords: n W(n) Fix_rho Fix_rhosigma a(n).
