# exact v_P(n!+eP) (capped at 25) for v>=3 survivors, computed mod P^25
import sys
mx=0
for line in open(sys.argv[1]):
    n,e,P,v=line.split()
    if not v.startswith('v>='): continue
    n,e,P=int(n),int(e),int(P); M=P**25; f=1
    for i in range(2,n+1): f=f*i%M
    x=(f+e*P)%M; k=0
    while k<25 and x%P==0: x//=P; k+=1
    mx=max(mx,k); print(n,e,P,"v=",k)
print("max v",mx,"OK" if mx<23 else "FAIL")
