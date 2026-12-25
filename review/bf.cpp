#include <bits/stdc++.h>
using namespace std;
int main(int argc,char**argv){int X=atoi(argv[1]);int n=X-1;
 for(int k=2;k<=7;k++){int best=0;
  for(unsigned m=0;m<(1u<<n);m++){int a[32],c=0;for(int i=0;i<n;i++)if(m>>i&1)a[c++]=i+1;
    int F=0;for(int i=0;i+k<=c;i++){long long l=1;for(int j=i;j<i+k;j++){l=l/__gcd(l,(long long)a[j])*a[j];if(l>=X)break;}if(l<X)F++;}
    best=max(best,F);}
  printf("%d %d %d\n",X,k,best);}
}
