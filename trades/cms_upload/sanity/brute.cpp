// Brute force DP O(len*k) per query (used for stress testing).
#include "trades.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<long long> max_profits(vector<int> A,vector<int> L,vector<int> R,vector<int> K){
	int q=L.size();vector<ll> res(q);
	for(int i=0;i<q;i++){
		int k=K[i];vector<ll> b(k+1,LLONG_MIN/4),s(k+1,0);
		for(int t=L[i];t<=R[i];t++)for(int j=k;j>=1;j--){s[j]=max(s[j],b[j]+A[t]);b[j]=max(b[j],s[j-1]-A[t]);}
		res[i]=s[k];
	}
	return res;
}
