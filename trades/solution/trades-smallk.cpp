// Subtasks 0,1,5 (k<=20): segment tree; per node and hold-state a concave profit function of #buys, truncated at 20.
#include "trades.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int C=21;
struct Fn{int lo,sz;ll v[C];};
static void mk(const Fn&a,const Fn&b,Fn&o){
	o.lo=a.lo+b.lo;o.sz=0;if(!a.sz||!b.sz||o.lo>=C)return;
	int s=min(a.sz+b.sz-1,C-o.lo),i=0,j=0;o.sz=s;o.v[0]=a.v[0]+b.v[0];
	for(int t=1;t<s;t++){
		if(j==b.sz-1||(i<a.sz-1&&a.v[i+1]-a.v[i]>=b.v[j+1]-b.v[j]))i++;else j++;
		o.v[t]=a.v[i]+b.v[j];
	}
}
static void mx(const Fn&a,const Fn&b,Fn&o){
	if(!a.sz){o=b;return;}if(!b.sz){o=a;return;}
	int lo=min(a.lo,b.lo),hi=max(a.lo+a.sz,b.lo+b.sz);o.lo=lo;o.sz=hi-lo;
	for(int j=lo;j<hi;j++){
		ll x=LLONG_MIN;
		if(j>=a.lo&&j<a.lo+a.sz)x=a.v[j-a.lo];
		if(j>=b.lo&&j<b.lo+b.sz)x=max(x,b.v[j-b.lo]);
		o.v[j-lo]=x;
	}
}
struct Nd{Fn f[4];};
vector<long long> max_profits(vector<int> A,vector<int> L,vector<int> R,vector<int> K){
	int n=A.size(),q=L.size(),sz=1;while(sz<n)sz<<=1;
	vector<Nd> t(2*sz);Fn u,w;
	for(int i=0;i<n;i++){
		Nd&d=t[sz+i];d.f[0]={0,1,{0}};d.f[1]={1,1,{-A[i]}};d.f[2]={0,1,{A[i]}};d.f[3]={0,2,{0,0}};
	}
	for(int i=sz-1;i;i--){
		if(2*i>=sz+n||(2*i<sz&&!t[2*i].f[0].sz))continue;
		if(2*i+1>=sz+n||(2*i+1<sz&&!t[2*i+1].f[0].sz)){t[i]=t[2*i];continue;}
		for(int s=0;s<4;s++){int x=s>>1,y=s&1;mk(t[2*i].f[x*2],t[2*i+1].f[y],u);mk(t[2*i].f[x*2+1],t[2*i+1].f[2+y],w);mx(u,w,t[i].f[s]);}
	}
	vector<ll> res(q);vector<int> ls,rs;
	for(int i=0;i<q;i++){
		ls.clear();rs.clear();
		for(int l=L[i]+sz,r=R[i]+sz+1;l<r;l>>=1,r>>=1){if(l&1)ls.push_back(l++);if(r&1)rs.push_back(--r);}
		ls.insert(ls.end(),rs.rbegin(),rs.rend());
		Fn c0={0,1,{0}},c1={0,0,{}},n0,n1;
		for(int v:ls){
			mk(c0,t[v].f[0],u);mk(c1,t[v].f[2],w);mx(u,w,n0);
			mk(c0,t[v].f[1],u);mk(c1,t[v].f[3],w);mx(u,w,n1);
			c0=n0;c1=n1;
		}
		ll best=0;int k=min(K[i],C-1);
		for(int j=0;j<c0.sz&&c0.lo+j<=k;j++)best=max(best,c0.v[j]);
		res[i]=best;
	}
	return res;
}
