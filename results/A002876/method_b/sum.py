import sys, re
W = {}
for f in sys.argv[1:]:
    for line in open(f):
        m = re.match(r"W (\d+) (\d+) (\d+)", line)
        if m: W[(int(m[1]), int(m[2]))] = int(m[3])
for n in range(1, 13):
    if all((k, n) in W for k in range(1, n + 1)):
        print(n, sum(W[(k, n)] for k in range(1, n + 1)))
