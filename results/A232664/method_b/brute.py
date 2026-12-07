# Independent exhaustive check (itertools permutations, exact), small n only.
import itertools,sys
for n in range(1,int(sys.argv[1])+1):
    c=0
    for q in itertools.permutations(range(1,n)):
        s=0;g=1
        for j in range(n-2):
            s=(s+q[j])%n
            if s==0: g=0;break
        c+=g
    print(n,c)
