# Compare run output (lines "n W fix_rho fix_rhosigma a(n)") with the OEIS data field.
import re, sys
txt = open('data/entries/A001997.seq').read()
data = [int(x) for x in ''.join(re.findall(r'^%[STU] A001997 (.*)$', txt, re.M)).replace(' ', '').split(',') if x]
got = {}
for line in open(sys.argv[1]):
    p = line.split()
    if len(p) == 5 and p[0].isdigit():
        got[int(p[0])] = int(p[4])
bad = [n for n in range(len(data)) if n in got and got[n] != data[n]]
print('known terms:', len(data), 'checked:', sorted(n for n in got if n < len(data)), 'mismatches:', bad)
with open('terms.txt', 'w') as f:
    for n in sorted(got):
        if n >= len(data) and not bad:
            f.write(f'{n} {got[n]}\n')
print(open('terms.txt').read())
