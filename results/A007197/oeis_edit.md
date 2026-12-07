# OEIS edit for A007197

## DATA (append a(16)-a(23); 251 characters)
1,5,31,209,1476,10739,79780,601905,4595485,35419710,275109858,2150537435,16901814190,133452123796,1057920031536,8415814301249,67154532191892,537329475734825,4309891197881968,34645390262565934,279053008719294358,2251703565578609928,18199124231586214680

The certified terms run to a(34). That does not fit in the data field, so a b-file for n = 1..34 (terms.txt in this directory) will be uploaded.

## %E line
%E A007197 a(16)-a(34) from <contributor name>, Dec 07 2026

## PROG
No PROG entry is proposed. The shorter program is method A: flm.c (77 lines of C) plus the Python driver run.py (36 lines), with multi-prime CRT. That is too long for a PROG field. The code can be supplied as a link if the editors want it.

## Comment for the editors
The new terms were computed from the definition in the entry's %C line: a(n) = (-1)^(n+1) [z^n] z d/dz log kappa(z), where kappa is the hard-square partition function per site (Baxter, Enting & Tsang 1980). Two programs written separately compute them, and they agree exactly on a(16)-a(34):
(A) Enting's finite-lattice method on open w x l rectangles, with transfer matrices per rectangle. It is exact through z^(s-1), and s = 50 was used.
(B) A transfer matrix on a periodic cylinder of circumference L, where the dominant eigenvalue comes from power iteration on power series. It is exact for n <= L-1, and L = 16..35 was used.
Both use exact modular arithmetic with CRT reconstruction and a consistency check on the redundant modulus or range. Both reproduce all 15 existing terms.
Method A also produced a(35)-a(49). These have not been checked independently, so they are not submitted.
Note: we did not verify the identification in the name (b.c.c. lattice animals) independently. The terms were computed from the hard-square definition in the %C line. That this definition reproduces a(1)-a(15) supports the identification.


## Audit notes (adversarial review, 2 independent auditors; include the caveats below in the submission comment)

Verdicts: pass-with-caveats, pass-with-caveats

- Caveat: Terms computed from the hard-square definition in %C (rho = z d/dz log kappa), using two separately written exact programs (finite-lattice method; cylinder transfer matrix), which agree on a(16)-a(34). The b.c.c.-animal interpretation in the name was not verified independently. The hard-square series kappa(z) is already known to 92 terms (Y. Chan, "Series expansions from the corner transfer matrix renormalization group method: the hard squares model", J. Phys. A 45 (2012) 085001, arXiv:1107.1677; see also I. Jensen, Comment, J. Phys. A (2012), arXiv:1208.1060). The terms here are therefore consistent with, and in principle derivable from, published data, and these references should be added (%H/%D) in the submission.
- Caveat: Terms a(16)-a(34) also follow from the published low-density series of the hard-square partition function per site, kappa(z): Y.-B. Chan, "Series expansions from the corner transfer matrix renormalization group method: the hard-squares model", J. Phys. A 45 (2012) 085001, arXiv:1107.1677, which gives kappa through z^91 (according to Chan, Baxter, Enting & Tsang 1980 computed it through z^43). a(n) = (-1)^(n+1) [z^n] z d/dz log kappa(z), computed from Chan's table, agrees with both of our independent computations for every n <= 34 (and with our method A for n <= 49). Our contribution is an independent recomputation and a b-file, not a first determination. The terms were computed from the hard-square definition in %C, not by enumerating animals. The binomial-type transform -rho(-x/(1+x)) gives A007195 (strict bcc animals: 1,4,22,130,807,...).
- Prior literature: Y. Chan, Series expansions from the corner transfer matrix renormalization group method: the hard squares model, J. Phys. A 45 (2012) 085001, arXiv:1107.1677. Gives kappa(z) for hard squares to 92 terms, which implies a(n) far beyond n=34. I. Jensen, Comment on the above, J. Phys. A (Dec 2012), arXiv:1208.1060. Baxter, Enting & Tsang, J. Stat. Phys. 22 (1980) 465-489 (already cited in the entry) gave a long kappa series, probably covering many of these terms. Their exact length was not checked. I could not search OEIS itself for duplicate sequences: the local oeisdata mirror is an empty sparse checkout, and the oeis.org search was blocked.
- Prior literature: Y.-B. Chan, J. Phys. A: Math. Theor. 45 (2012) 085001, arXiv:1107.1677: appendix table of the hard-squares kappa coefficients for z^0..z^91. The density series a(1)..a(91) follows directly, and I checked that it matches all 34 claimed terms plus method A's a(35)..a(49). R. J. Baxter, I. G. Enting, S. K. Tsang, J. Stat. Phys. 22 (1980) 465-489: low-density series to 43 terms, per Chan; I did not inspect their table directly. R. J. Baxter, Annals of Combinatorics 3 (1999) 191, cond-mat/9811264: kappa to z^13 only. A web search found no source printing the density coefficients a(16)+ verbatim (e.g. no hits for 8415814301249).
