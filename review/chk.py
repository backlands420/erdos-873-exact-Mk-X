import subprocess,math
from functools import reduce
claims={100:[16,11,9,8,7,6],200:[23,16,15,14,13,12],300:[28,19,17,16,15,14],1000:[54,32,29]}
claims[(300,8)]=13
def F(A,X,k):
    c=0
    for i in range(len(A)-k+1):
        if reduce(lambda a,b:a*b//math.gcd(a,b),A[i:i+k])<X:c+=1
    return c
for X,v in claims.items():
    if isinstance(X,tuple): X,ks,vals=X[0],[8],[v]
    else: ks=list(range(2,2+len(v)));vals=v
    for k,c in zip(ks,vals):
        out=subprocess.run(["./dp",str(X),str(k)],capture_output=True,text=True).stdout.split("\n")
        A=list(map(int,out[1][2:].split()))
        assert A==sorted(set(A)) and all(1<=a<X for a in A)
        f=F(A,X,k); print(X,k,"claim",c,"explicit F",f,"OK" if f==c else "LB-FAIL", "dp",out[0].split("M=")[1].split()[0])
