// Erdos #873: M_k(X) = max over A of #{i : lcm(a_i..a_{i+k-1}) < X}.
// Only elements of "good windows" (k-subsets of [1,X-1] with lcm < X) matter.
// Sweep by the last element a of a window; node = (k-1)-tuple; f(node) = best score of a prefix ending in node.
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <vector>
#include <unordered_map>
#include <numeric>
#include <algorithm>
typedef unsigned __int128 u64; typedef long long ll;
struct H{size_t operator()(const u64&k)const{uint64_t a=(uint64_t)k,b=(uint64_t)(k>>64);a^=b*0x9E3779B97F4A7C15ULL;a^=a>>29;a*=0xBF58476D1CE4E5B9ULL;a^=a>>32;return a;}};
static int X,K;
static std::vector<int> B;                       // B[v] = best score using only elements <= v
static std::unordered_map<u64,int,H> f;            // node key -> f
static int win[16];
static u64 nwin=0;
static inline u64 key(const int*t,int n){u64 k=(u64)n;for(int i=0;i<n;i++)k=(k<<14)|(u64)t[i];return k;}
static inline int lcmi(int a,int b){return a/std::__gcd(a,b)*b;}
static std::vector<std::pair<u64,int>> pending;  // updates for the current a
static void emit(int a){
  // win[0..K-1] ascending, win[K-1]=a
  nwin++;
  // base = best of: fresh start (only elements < win[0]) or a chain whose last good window shares exactly the first t elements (t=1..K-1) with this one
  int base=B[win[0]-1];
  for(int t=1;t<=K-1;t++){ u64 kp=key(win,t); auto it=f.find(kp); if(it!=f.end()&&it->second>base) base=it->second; }
  for(int t=1;t<=K-1;t++) pending.push_back({key(win+K-t,t),base+1});
}
static void dfs(int a,int depth,int cur,int hi){ // choose win[depth] < hi, descending; depth counts down from K-2
  if(depth<0){emit(a);return;}
  // need depth+1 more elements, each smaller than hi, distinct: lowest possible is 1..depth+1
  for(int b=hi-1;b>=depth+1;b--){
    int l=lcmi(cur,b); if(l>=X)continue;
    win[depth]=b; dfs(a,depth-1,l,b);
  }
}
int main(int argc,char**argv){
  X=atoi(argv[1]);K=atoi(argv[2]);
  if(X>16383||K-1>8){fprintf(stderr,"range\n");return 1;}
  B.assign(X+1,0);
  for(int a=K;a<X;a++){
    pending.clear(); win[K-1]=a;
    if(K==1){} else dfs(a,K-2,a,a);
    int best=B[a-1];
    for(auto&p:pending){ auto it=f.find(p.first); if(it==f.end()) f[p.first]=p.second; else if(p.second>it->second) it->second=p.second; }
    for(auto&p:pending){ int v=f[p.first]; if(v>best)best=v; }
    B[a]=best;
  }
  printf("%d %d %d windows=%llu nodes=%zu\n",X,K,B[X-1>0?X-1:0],(unsigned long long)nwin,f.size());
}
