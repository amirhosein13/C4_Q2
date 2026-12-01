// Correct but deduplicates queries with std::unordered_map keyed by (L*(n+1)+R)*(n+1)+K; killed by anti-hash tests (TLE).
#include "trades.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct F{int off,lo,sz;};
static vector<ll> pool,t1,t2,t3;
static vector<array<F,4>> fn;
static vector<int> lc,rc;
static int nn;
const ll M=1<<18;
struct alignas(64) Nd{int off[4],lo[4],sz[4],p[4];};
static vector<Nd> nd;
static void mink(const F&x,const F&y,vector<ll>&o,int&lo){
	lo=x.lo+y.lo;int s=x.sz+y.sz-1;o.resize(s);
	const ll*X=&pool[x.off],*Y=&pool[y.off];int i=0,j=0;o[0]=X[0]+Y[0];
	for(int t=1;t<s;t++){
		if(j==y.sz-1||(i<x.sz-1&&X[i+1]-X[i]>=Y[j+1]-Y[j]))i++;else j++;
		o[t]=X[i]+Y[j];
	}
}
static F add(const vector<ll>&v,int lo){F f{(int)pool.size(),lo,(int)v.size()};pool.insert(pool.end(),v.begin(),v.end());return f;}
static int build(int l,int r,const vector<int>&a){
	int v=nn++;fn.push_back({});lc.push_back(-1);rc.push_back(-1);
	if(l==r){
		fn[v][0]=add({0},0);fn[v][1]=add({-a[l]},1);fn[v][2]=add({a[l]},0);fn[v][3]=add({0,0},0);
		return v;
	}
	int m=(l+r)/2;int x=build(l,m,a),y=build(m+1,r,a);lc[v]=x;rc[v]=y;
	for(int s=0;s<4;s++){
		int A=s>>1,B=s&1,l1,l2;
		mink(fn[x][A*2],fn[y][B],t1,l1);mink(fn[x][A*2+1],fn[y][2+B],t2,l2);
		int h1=l1+t1.size()-1,h2=l2+t2.size()-1,lo=min(l1,l2),hi=max(h1,h2);
		t3.assign(hi-lo+1,LLONG_MIN);
		for(int j=l1;j<=h1;j++)t3[j-lo]=max(t3[j-lo],t1[j-l1]);
		for(int j=l2;j<=h2;j++)t3[j-lo]=max(t3[j-lo],t2[j-l2]);
		fn[v][s]=add(t3,lo);
	}
	return v;
}
const int B=32;
static int qs;
static void dec(int v,int l,int r,int ql,int qr,vector<array<int,2>>&o){
	if(qr<l||r<ql)return;
	if(ql<=l&&r<=qr){
		if(r-l+1>=B)o.push_back({-v-1,0});
		else if((int)o.size()>qs&&o.back()[0]>=0&&o.back()[1]==l-1)o.back()[1]=r;
		else o.push_back({l,r});
		return;
	}
	int m=(l+r)/2;dec(lc[v],l,m,ql,qr,o);dec(rc[v],m+1,r,ql,qr,o);
}
static vector<ll> solve(vector<int> A,vector<int> L,vector<int> R,vector<int> K){
	int n=A.size(),q=L.size();
	pool.reserve((size_t)n*40);build(0,n-1,A);
	vector<int> st(q+1,0);vector<array<int,2>> nodes;
	for(int i=0;i<q;i++){qs=nodes.size();dec(0,0,n-1,L[i],R[i],nodes);st[i+1]=nodes.size();}
	vector<int> lo(q,0),hi(q,1000000),ord,rs(n,0);vector<ll> ans(q,0),ps(n,0);
	for(int i=1;i<n;i++)ps[i]=ps[i-1]+max(0,A[i]-A[i-1]),rs[i]=rs[i-1]+(A[i]>A[i-1]&&(i==1||A[i-1]<=A[i-2]));
	for(int i=0;i<q;i++)if(K[i]>0){
		int l=L[i],r=R[i],c=l<r?rs[r]-rs[l]+(l>0&&A[l+1]>A[l]&&A[l]>A[l-1]):0;
		if(K[i]>=c)ans[i]=ps[r]-ps[l],lo[i]=hi[i];
	}
	nd.resize(nn);for(int v=0;v<nn;v++)for(int s=0;s<4;s++)nd[v].off[s]=fn[v][s].off,nd[v].lo[s]=fn[v][s].lo,nd[v].sz[s]=fn[v][s].sz;
	while(1){
		ord.clear();
		for(int i=0;i<q;i++)if(K[i]>0&&lo[i]<hi[i])ord.push_back(i);
		if(ord.empty())break;
		sort(ord.begin(),ord.end(),[&](int x,int y){return lo[x]+hi[x]>lo[y]+hi[y];});
		for(auto&d:nd)memset(d.p,0,sizeof d.p);
		for(int oi=0;oi<(int)ord.size();oi++){
			int i=ord[oi];
			if(oi+2<(int)ord.size()){int w=ord[oi+2];for(int t=st[w];t<st[w+1];t++)if(nodes[t][0]<0)__builtin_prefetch(&nd[-nodes[t][0]-1]);}
			if(oi+1<(int)ord.size()){int w=ord[oi+1];for(int t=st[w];t<st[w+1];t++)if(nodes[t][0]<0){Nd&d=nd[-nodes[t][0]-1];for(int s=0;s<4;s++)__builtin_prefetch(&pool[d.off[s]+d.p[s]]);}}
			ll lam=(lo[i]+hi[i])/2,c0=0,c1=LLONG_MIN/2;
			for(int t=st[i];t<st[i+1];t++){
				if(nodes[t][0]>=0){
					for(int x=nodes[t][0];x<=nodes[t][1];x++){
						ll a=A[x],n0=max(c0,c1+a*M),n1=max(c0-(a+lam)*M-1,c1);c0=n0;c1=n1;
					}
					continue;
				}
				Nd&d=nd[-nodes[t][0]-1];ll e[4];
				for(int s=0;s<4;s++){
					int p=d.p[s];const ll*X=&pool[d.off[s]];
					while(p+1<d.sz[s]&&X[p+1]-X[p]>lam)p++;
					d.p[s]=p;ll j=d.lo[s]+p;e[s]=(X[p]-lam*j)*M-j;
				}
				ll n0=max(c0+e[0],c1+e[2]),n1=max(c0+e[1],c1+e[3]);c0=n0;c1=n1;
			}
			ll val=-((-c0)>>18),cnt=val*M-c0;
			if(cnt<=K[i])hi[i]=lam,ans[i]=val+lam*K[i];else lo[i]=lam+1;
		}
	}
	return ans;
}
vector<long long> max_profits(vector<int> A,vector<int> L,vector<int> R,vector<int> K){
	int q=L.size();unordered_map<ll,int> seen;vector<int> rep(q),U;
	for(int i=0;i<q;i++){ll key=((ll)L[i]*(ll)(A.size()+1)+R[i])*(ll)(A.size()+1)+K[i];auto it=seen.find(key);if(it==seen.end()){seen[key]=U.size();rep[i]=U.size();U.push_back(i);}else rep[i]=it->second;}
	vector<int> L2,R2,K2;for(int i:U)L2.push_back(L[i]),R2.push_back(R[i]),K2.push_back(K[i]);
	vector<ll> r2=solve(A,L2,R2,K2),out(q);for(int i=0;i<q;i++)out[i]=r2[rep[i]];
	return out;
}
