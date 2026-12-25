// Exact DP: state = longest suffix (<=k-1 elems) of chosen sequence whose lcm < X (elements further back can't be in any future good window).
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long u64; typedef long long ll;
int X,K,B; bool SHORT=true;
static ll L[1100][1100];
struct Entry{u64 key; short val; short nxt;};
vector<Entry> tab; size_t mask_, cnt=0;
inline size_t h(u64 k){k^=k>>33;k*=0xff51afd7ed558ccdULL;k^=k>>33;k*=0xc4ceb9fe1a85ec53ULL;k^=k>>33;return k;}
Entry* find(u64 key){size_t i=h(key)&mask_;while(tab[i].key!=~0ULL&&tab[i].key!=key)i=(i+1)&mask_;return &tab[i];}
void grow(){vector<Entry> o;o.swap(tab);size_t n=o.size()*2;tab.assign(n,Entry{~0ULL,0,0});mask_=n-1;for(auto&e:o)if(e.key!=~0ULL){*find(e.key)=e;}}
vector<int> g1; vector<short> suf; // suf[v]=max_{w>=v} g1[w]
u64 enc(const int*a,int n){u64 k=0;for(int i=0;i<n;i++)k=(k<<B)|a[i];return k;}
int solve(const int*a,int n){
  u64 key=enc(a,n);
  // (n encoded in the zero-padding impossible since values>=1; length given by leading values; add n tag in top bits)
  Entry*e=find(key); if(e->key==key) return e->val;
  int last=n?a[n-1]:0; int best=0,bn=0;
  int t[16];
  for(int v=last+1;v<X;v++){
    // compute suffix
    ll cur=v;int slen=1;
    for(int j=n-1;j>=0;j--){cur=L[cur][a[j]]; if(cur>=X)break; slen++;}
    if(SHORT && slen==1 && n>=1){ // v incompatible with last: state {v}, gain 0 -> use suffix max
      // all incompatible v's behave as g1[v]; compatible ones handled below. Using suf (superset) is valid lower bound & attained as max
      continue;
    }
    int gain=(slen>=K);
    int keep=min(slen,K-1);
    int tl=n+1; for(int i=0;i<n;i++)t[i]=a[i]; t[n]=v;
    int val=gain+solve(t+tl-keep,keep);
    if(val>best){best=val;bn=v;}
  }
  if(SHORT && n>=1 && last+1<X){ int s=suf[last+1]; if(s>best){best=s;bn=-1;} }
  e=find(key); // re-find after possible growth
  if(e->key==~0ULL){ if((cnt+1)*2>tab.size()){grow();e=find(key);} e->key=key;cnt++;}
  e->val=best;e->nxt=bn;return best;
}
int main(int argc,char**argv){
  X=atoi(argv[1]);K=atoi(argv[2]); if(argc>3)SHORT=atoi(argv[3]);
  B=1;while((1<<B)<X)B++; if((K-1)*B>63){fprintf(stderr,"too wide\n");return 1;}
  for(int i=1;i<X;i++)for(int j=1;j<X;j++){ll g=__gcd(i,j);L[i][j]=(ll)i/g*j; if(L[i][j]>=X)L[i][j]=X;} // cap (cap preserves comparisons only if capped values aren't reused: cur capped breaks loop)
  tab.assign(1<<20,Entry{~0ULL,0,0});mask_=tab.size()-1;
  // L index cur<X guaranteed since we break when cur>=X; L[cur][a] needs cur<X ok.
  g1.assign(X+2,0);suf.assign(X+2,0);
  if(SHORT){ for(int v=X-1;v>=1;v--){int a[1]={v}; g1[v]=(K==1)?0:solve(a,1); suf[v]=max<int>(suf[v+1],g1[v]);} }
  int best=0; if(SHORT) best=suf[1]; else best=solve(nullptr,0);
  // reconstruct
  vector<int> A;
  { // pick start
    int st=-1; if(SHORT){for(int v=1;v<X;v++)if(g1[v]==best){st=v;break;}} else st=find(enc(nullptr,0)|0)->nxt;
    vector<int> cur; if(best>0||true){ if(st>0){A.push_back(st);} }
    // walk
    vector<int> tr; if(st>0)tr.push_back(st);
    while(!tr.empty()){
      int n=tr.size(); u64 key=enc(tr.data(),n); Entry*e=find(key);
      if(e->key!=key||e->nxt==0)break;
      int v=e->nxt;
      if(v==-1){ // jump to best incompatible: find w>last with g1[w]==suf[last+1], tracked state becomes {w}
        int last=tr.back(); int w=-1; for(int x=last+1;x<X;x++)if(g1[x]==suf[last+1]){w=x;break;}
        A.push_back(w); tr.assign(1,w); continue; }
      ll cur=v;int slen=1;for(int j=n-1;j>=0;j--){cur=L[cur][tr[j]];if(cur>=X)break;slen++;}
      int keep=min(slen,K-1); tr.push_back(v); tr.erase(tr.begin(),tr.end()-keep); A.push_back(v);
    }
  }
  // direct check
  auto lcmv=[&](int s,int e){ll c=1;for(int i=s;i<e;i++){c=c/__gcd(c,(ll)A[i])*A[i];}return c;};
  int F=0;for(int i=0;i+K<=(int)A.size();i++)if(lcmv(i,i+K)<X)F++;
  bool inc=true;for(size_t i=1;i<A.size();i++)if(A[i]<=A[i-1])inc=false;
  printf("X=%d k=%d M=%d states=%zu | check F(A)=%d incr=%d max<X=%d |A|=%zu\nA=",X,K,best,cnt,F,(int)inc,(int)(A.empty()||A.back()<X),A.size());
  for(int v:A)printf("%d ",v);puts("");
}
