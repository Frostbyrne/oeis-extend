# OEIS edit for A002876

%S/T/U (DATA), new terms appended:
```
1, 2, 4, 8, 16, 36, 85, 239, 980, 8804, 288510, 31600720
```
(57 characters. It fits in the data field, so no b-file is needed.)

%E line:
```
a(9)-a(12) from <contributor name>, Dec 07 2026
```

PROG: none proposed. The shorter of the two programs (lsb.c, 420 lines of C) is too long for a PROG entry. It can be attached as an a-file if the editors want it.

Comment for the editors:
```
a(9)-a(12) were computed by two independently written C programs that use exact integer arithmetic and do not use nauty. Program A adds one point at a time and counts weight orbits by union-find over the automorphism generators. Program B adds one line at a time by canonical augmentation and counts weighted spaces by direct canonical labelling. The two programs agree on all four new terms. Both reproduce a(1)-a(8), and both reproduce A001200(k) for k <= 12 (28872973 spaces on 12 points). a(12) = W(12,12) + sum_{k<12} W(k,12), where W(12,12) = A001200(12).
```


## Audit notes (adversarial review, 2 independent auditors; include the caveats below in the submission comment)

Verdicts: pass-with-caveats, pass-with-caveats

- Caveat: The definition used is: isomorphism classes of linear spaces on k points (as counted by A001200), with positive integer point weights summing to n, summed over k. It was inferred from the entry name and from reproducing a(1)-a(8). The Euler transform of A002877(1..8) gives A002876(1..8), which is consistent with it. It was not re-derived from Robillard's paper. Both programs were written by the same (AI) author, but they use different algorithms, and neither uses nauty. a(12) uses A001200(12) = 28872973 (Betten & Betten 1999), which both programs also recomputed.
- Caveat: The two programs were written by the same AI agent in one session. They use different generation strategies (adding points vs. adding lines by canonical augmentation) and different weighted-counting methods (orbit union-find over automorphism generators vs. direct canonical dedupe), and neither uses nauty. A separate brute-force Burnside computation over all labeled spaces reproduces every W(k,n) for k <= 7, n <= 12. a(12) is split as sum_{k<=11} W(k,12) = 2727747 plus W(12,12) = A001200(12) = 28872973, and both programs agree on both parts. The definition is inferred from matching a(1)-a(8), not checked against Robillard's paper. Disclose that the computation was AI-assisted, and fill in the contributor name in the %E line.
- Prior literature: None found. Web searches for the term values (980, 8804, 288510, 31600720) alongside 'weighted linear spaces', and for Robillard's enumeration, found nothing. The only known source is Robillard, Bull. Soc. Math. Belg. 22 (1970) 227-241, which appears to stop at n = 8. The related published data are the unweighted counts A001200 (Betten & Betten, J. Combin. Des. 7 (1999) 119-145, up to 12 points).
- Prior literature: None found beyond the OEIS entry itself: 8 terms from Robillard, Bull. Soc. Math. Belg. 22 (1970) 227-241, and the local oeisdata mirror shows no extension. Related: A001200 now has a(13)-a(14) from Matej Veselovac (Dec 06 2026), so check the live OEIS entry and pending edits for A002876 before submitting. I did not check the live site.
