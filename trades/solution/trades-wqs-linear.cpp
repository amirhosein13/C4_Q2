// Subtasks 0,3,4: WQS binary search per query, linear DP on the range. O(q * n * log V).
#include "trades.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll M=1<<18;
vector<long long> max_profits(vector<int> A,vector<int> L,vector<int> R,vector<int> K){
	int q=L.size();vector<ll> res(q,0);
	for(int i=0;i<q;i++){
		if(!K[i])continue;
		int lo=0,hi=1000000;
		while(lo<hi){
			ll lam=(lo+hi)/2,c0=0,c1=LLONG_MIN/2;
			for(int x=L[i];x<=R[i];x++){ll a=A[x],n0=max(c0,c1+a*M),n1=max(c0-(a+lam)*M-1,c1);c0=n0;c1=n1;}
			ll val=-((-c0)>>18),cnt=val*M-c0;
			if(cnt<=K[i])hi=lam,res[i]=val+lam*K[i];else lo=lam+1;
		}
	}
	return res;
}
