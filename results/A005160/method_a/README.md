# A005160 method A (proven product formulas)

Quarter-turn symmetric ASMs (Kuperberg 2002 for even order, Razumov-Stroganov 2005 for odd order):
- A_QT(4m) = A_HT(2m) A(m)^2, A_QT(4m+1) = A_HT(2m+1) A(m)^2, A_QT(4m-1) = A_HT(2m-1) A(m)^2, A_QT(4m+2) = 0
- A(m) = prod_{i<m} (3i+1)!/(m+i)!; A_HT(2m) = prod_{i<m} (3i)!(3i+2)!/((m+i)!)^2; A_HT(2m+1) = A_HT(2m) m!(3m)!/((2m)!)^2

Exact rational arithmetic (Python Fraction), asserting integrality. qt.py asserts that all 16 known terms are reproduced.
brute.py enumerates ASMs directly and counts the rotation-invariant ones, as an independent check for n<=7. All of them match.

Commands:
    nice -n 19 python3 qt.py 60 > terms.txt      # under 1 s
    nice -n 19 python3 -u brute.py 7             # about 10 s
