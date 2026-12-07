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
