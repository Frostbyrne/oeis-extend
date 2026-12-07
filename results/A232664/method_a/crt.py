import sys, math
P=18446744073709551557; M=2**64
for line in open(sys.argv[1]):
    n,a,b=map(int,line.split())
    x=(a+M*((b-a)*pow(M,-1,P)%P))%(M*P)
    assert x < math.factorial(n-1)  # bound; CRT modulus 2^128-ish exceeds (n-1)!
    print(n,x)
