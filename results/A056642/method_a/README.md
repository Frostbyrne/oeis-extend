# A056642 (labeled linear spaces on n points), method A

## Commands
    gcc -O2 -march=native -o ls ls.c
    nice -n 19 ./ls 10        # store iso classes up to 10 points; prints a(1..10), and a(11), a(12) by the extension formulas
    nice -n 19 ./ls 11        # store iso classes up to 11 points; prints a(1..11), a(12), a(13)   (~3 min, 65 MB RAM)
    nice -n 19 ./ls 11 1      # same, and also checks the closed form against direct enumeration of I for every class
Outputs are in run10.txt, run11.txt and run11_fullcheck.txt. There are no other files.

## Method
* Delete point n from a linear space on [n] and you get a linear space on [n-1]. The deletion is undone by choosing a set I of pairwise
  disjoint lines that the new point joins. Every other point gets a new 2-line with the new point. This is a bijection.
* Iso classes are generated level by level using this extension. The canonical form is our own code: partition refinement plus
  individualization, pruned by transposition automorphisms ("twins"). nauty is not installed.
  The labeled weight of a class is w_T = sum over (S,I) with S+I ~ T of w_S. No automorphism groups are needed for this.
  As a check, every w_T must divide n!.
  The class counts 1,1,2,3,5,10,24,69,384,5250,232929 match A001200.
* a(L+1) = sum_S w_S D(S), where D(S) is the number of sets of pairwise disjoint lines in S. D(S) = h(full), with h a DP over point subsets.
* a(L+2) = sum_S w_S sum_I D(S+I). Inclusion-exclusion over J subset of I, followed by swapping the sums, gives
  sum_R s(R) [h(R)^2 + sum_{L subset R} h(R\L)^2 + sum_{x in R} h(R\x)^2], where s(R) = sum over disjoint line sets J
  covering exactly the complement of R of (-1)^|J|. The program checks this against direct enumeration of I with
  inclusion-exclusion (mode `./ls L 1`).

## Checks
* a(1..10) reproduce exactly.
* a(11): the level sum with L=11 equals the value from ./ls 10 and from ./ls 9.
* a(12): the values from ./ls 10 (two-step formula) and ./ls 11 (D formula) agree.
* a(13): computed only with L=11. The closed form equals direct enumeration for every class at L<=10, and at L=11 (see run11_fullcheck.txt).

## Not done
a(14) would need the 28,872,973 iso classes on 12 points. That is about 4.6e8 canonicalizations at roughly 10 us each,
so more than 75 minutes, and several GB of RAM. It was not attempted.
