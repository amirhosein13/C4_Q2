// WRONG greedy: repeatedly take the best single trade among the remaining free pieces (pieces left/right of chosen trades).
#include "trades.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static vector<int> a;
static array<int,3> best(int l,int r){ // profit, buy, sell
	array<int,3> b={0,-1,-1};int mi=l;
	for(int x=l;x<=r;x++){if(a[x]<a[mi])mi=x;if(a[x]-a[mi]>b[0])b={a[x]-a[mi],mi,x};}
	return b;
}
vector<long long> max_profits(vector<int> A,vector<int> L,vector<int> R,vector<int> K){
	a=A;int q=L.size();vector<ll> res(q);
	for(int i=0;i<q;i++){
		priority_queue<array<int,5>> pq;auto push=[&](int l,int r){if(l<r){auto b=best(l,r);if(b[0]>0)pq.push({b[0],b[1],b[2],l,r});}};
		push(L[i],R[i]);ll s=0;
		for(int j=0;j<K[i]&&!pq.empty();j++){auto t=pq.top();pq.pop();s+=t[0];push(t[3],t[1]-1);push(t[2]+1,t[4]);}
		res[i]=s;
	}
	return res;
}
