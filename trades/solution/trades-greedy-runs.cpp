// WRONG greedy: split the range into maximal increasing runs (valley->peak) and take the k most profitable runs.
#include "trades.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<long long> max_profits(vector<int> A,vector<int> L,vector<int> R,vector<int> K){
	int q=L.size();vector<ll> res(q);vector<ll> pr;
	for(int i=0;i<q;i++){
		pr.clear();int x=L[i];
		while(x<R[i]){
			while(x<R[i]&&A[x+1]<=A[x])x++;
			int v=x;while(x<R[i]&&A[x+1]>A[x])x++;
			if(x>v)pr.push_back(A[x]-A[v]);
		}
		sort(pr.rbegin(),pr.rend());ll s=0;
		for(int j=0;j<K[i]&&j<(int)pr.size();j++)s+=pr[j];
		res[i]=s;
	}
	return res;
}
