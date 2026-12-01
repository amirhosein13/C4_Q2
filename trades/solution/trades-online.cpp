// Correct but too slow: Aliens-trick binary search done online for every query, walking the segment tree and
// binary-searching inside every node for each lambda. O(q log V log^2 n).
#include "trades.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct F{int off,lo,sz;};
static vector<ll> pool,t1,t2,t3;
static vector<array<F,4>> fn;
static vector<int> lc,rc;
static int nn;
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
static ll lam,c0,c1;
static const ll M=1<<18;
static void walk(int v,int l,int r,int ql,int qr){
	if(qr<l||r<ql)return;
	if(ql<=l&&r<=qr){
		ll e[4];
		for(int s=0;s<4;s++){
			const F&f=fn[v][s];const ll*X=&pool[f.off];int a=0,b=f.sz-1;
			while(a<b){int m=(a+b+1)/2;if(X[m]-X[m-1]>lam)a=m;else b=m-1;}
			ll j=f.lo+a;e[s]=(X[a]-lam*j)*M-j;
		}
		ll n0=max(c0+e[0],c1+e[2]),n1=max(c0+e[1],c1+e[3]);c0=n0;c1=n1;return;
	}
	int m=(l+r)/2;walk(lc[v],l,m,ql,qr);walk(rc[v],m+1,r,ql,qr);
}
vector<long long> max_profits(vector<int> A,vector<int> L,vector<int> R,vector<int> K){
	int n=A.size(),q=L.size();
	build(0,n-1,A);
	vector<ll> ans(q,0);
	for(int i=0;i<q;i++){
		if(!K[i])continue;
		int lo=0,hi=1000000;
		while(lo<hi){
			lam=(lo+hi)/2;c0=0;c1=LLONG_MIN/2;walk(0,0,n-1,L[i],R[i]);
			ll val=-((-c0)>>18),cnt=val*M-c0;
			if(cnt<=K[i])hi=lam,ans[i]=val+lam*K[i];else lo=lam+1;
		}
	}
	return ans;
}
