// Subtask 1 (k<=1): segment tree with (min, max, best single trade).
#include "trades.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Nd{ll mn,mx,b;};
static Nd mg(const Nd&a,const Nd&b){return {min(a.mn,b.mn),max(a.mx,b.mx),max({a.b,b.b,b.mx-a.mn})};}
vector<long long> max_profits(vector<int> A,vector<int> L,vector<int> R,vector<int> K){
	int n=A.size(),q=L.size(),sz=1;while(sz<n)sz<<=1;
	vector<Nd> t(2*sz,{LLONG_MAX/4,LLONG_MIN/4,0});
	for(int i=0;i<n;i++)t[sz+i]={A[i],A[i],0};
	for(int i=sz-1;i;i--)t[i]=mg(t[2*i],t[2*i+1]);
	vector<ll> res(q);
	for(int i=0;i<q;i++){
		if(!K[i]){res[i]=0;continue;}
		Nd a={LLONG_MAX/4,LLONG_MIN/4,0},b=a;
		for(int l=L[i]+sz,r=R[i]+sz+1;l<r;l>>=1,r>>=1){if(l&1)a=mg(a,t[l++]);if(r&1)b=mg(t[--r],b);}
		res[i]=mg(a,b).b;
	}
	return res;
}
