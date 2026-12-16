#include <algorithm>
#include <array>
#include <cassert>
#include <cstdio>
#include <vector>
#include <cstdint>
#include <cmath>
using namespace std;
using I=int64_t;
const I Q=14LL*121*(1LL<<30), D=2520*Q;
struct Range{I lo,hi;};
using Box=array<Range,6>;
struct Trial{I k,j;};
int test(Range f,Range x,Trial t){
 I p=t.k*2520*x.lo+45*t.j*(t.j<0?f.hi:f.lo)+6*D;
 I q=t.k*2520*x.hi+45*t.j*(t.j<0?f.lo:f.hi)+6*D;
 I m=280*Q+273*f.lo, M=280*Q+273*f.hi;
 if(p/D==q/D && p%D>=M && q%D<=D-M)return 1;
 if((p+D/2)/D==(q+D/2)/D && (p+D/2)%D>D/2-m && (q+D/2)%D<D/2+m)return -1;
 return 0;
}
I nodes=0,gaps=0;
void search(Box b,const vector<Trial>&tt){
 ++nodes;
 if(8*b[1].lo>=7*Q||b[0].lo>b[1].hi||b[0].lo>b[2].hi||b[1].lo>b[2].hi)return;
 vector<Trial> keep;
 array<double,6> score{};
 for(auto t:tt){
  int a=test(b[0],b[3],t);if(a<0)continue;
  int c=test(b[1],b[4],t);if(c<0)continue;
  int d=test(b[2],b[5],t);if(d<0)continue;
  if(a+c+d==3)return;
  keep.push_back(t);
  double z=t.j/56.0;
  double w=(a?3:1)*(c?3:1)*(d?3:1)/(1.0+t.k*t.k+z*z);
  for(int i=0;i<3;i++)if(!(i==0?a:i==1?c:d)){
    score[i]+=w*(std::abs(z)+.1)*(b[i].hi-b[i].lo);
    score[i+3]+=w*t.k*(b[i+3].hi-b[i+3].lo);
  }
 }
 assert(!keep.empty());
 int i=max_element(score.begin(),score.end())-score.begin();
 auto [l,r]=b[i];I m=(l+r)/2;assert(l<m&&m<r);
 b[i]={l,m};search(b,keep);b[i]={m,r};search(b,keep);
}
void gap(int a,int b,int c,int n){
 if(a>b||b>c)return;
 ++gaps;
 for(int k=1;k<=60;k++)if(k%6){
   array<int,3>x{k*a%n,k*b%n,k*c%n};sort(x.begin(),x.end());
   int g=max({x[0],x[1]-x[0],x[2]-x[1],n-x[2]});
   if(200*(g-k)>=99*n)return;
 }
 assert(n<65536);
 for(int i=0;i<2;i++)for(int j=0;j<2;j++)for(int l=0;l<2;l++)
   gap(2*a+i,2*b+j,2*c+l,2*n);
}
bool endpoint(int i,int sign,Trial t){
 I W=5040*(40+i),P=2520*W;
 I x=3*W/14,y=x+13*i*(W/5040),f=40*W/(40+i);
 I a=t.k*2520*(W+sign*x)+45*t.j*W+6*P;
 I b=t.k*2520*(W+sign*y)+45*t.j*W+6*P;
 I c=t.k*2520*(W+sign*x)+45*t.j*f+6*P;
 I m=280*W+273*f, M=553*W;
 return a/P==b/P && b/P==c/P && a%P>=M && a%P<=P-M &&
        b%P>=M && b%P<=P-M && c%P>=m && c%P<=P-m;
}
int main(){
 gap(0,0,0,1);
 for(int i=1;i<=2;i++){
  vector<Trial> tt;
  for(int k=0;k<=32;k++)for(int j=-280;j<=280;j++){
   Trial t{k,j};if(endpoint(i,1,t)&&endpoint(5-i,-1,t))tt.push_back(t);
  }
  Range x={3*Q/14,11*Q/14},f={0,Q};nodes=0;
  search({Range{0,20*Q/121},f,f,x,x,x},tt);
  printf("case %d gap nodes %lld, trials %zu, boxes %lld\n",
         i,(long long)gaps,tt.size(),(long long)nodes);
 }
}
