# Brute-force check for A001997: enumerate every directed walk (4^n) as a set of
# lattice points with explicit coordinates, keep trails (no repeated edge),
# and count shapes by canonical form: normalise each trail under the 8 point
# symmetries of the square, both traversal directions, and translation
# (shift start to origin). Independent of turnwords.c (no turn words, no Burnside).
import sys
from itertools import product

SYM = [lambda x, y: (x, y), lambda x, y: (-y, x), lambda x, y: (-x, -y), lambda x, y: (y, -x),
       lambda x, y: (-x, y), lambda x, y: (y, x), lambda x, y: (x, -y), lambda x, y: (-y, -x)]
STEP = [(1, 0), (0, 1), (-1, 0), (0, -1)]

def canon(pts):
    best = None
    for seq in (pts, pts[::-1]):
        for g in SYM:
            q = [g(x, y) for x, y in seq]
            x0, y0 = q[0]
            t = tuple((x - x0, y - y0) for x, y in q)
            if best is None or t < best:
                best = t
    return best

def a(n):
    shapes = set()
    T = 0
    for ds in product(range(4), repeat=n):
        x = y = 0
        pts = [(0, 0)]
        used = set()
        ok = True
        for d in ds:
            nx, ny = x + STEP[d][0], y + STEP[d][1]
            e = frozenset(((x, y), (nx, ny)))
            if e in used:
                ok = False
                break
            used.add(e)
            x, y = nx, ny
            pts.append((x, y))
        if ok:
            T += 1
            shapes.add(canon(pts))
    return T, len(shapes)

for n in range(int(sys.argv[1]) + 1):
    T, c = a(n)
    print(n, T, c, flush=True)
