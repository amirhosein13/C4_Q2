// Subtask 2 (k = floor(len/2) => unlimited): sum of positive differences via prefix sums.
#include "trades.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
vector<long long> max_profits(vector<int> A,vector<int> L,vector<int> R,vector<int> K){
	int n=A.size(),q=L.size();vector<ll> p(n,0),res(q);
	for(int i=1;i<n;i++)p[i]=p[i-1]+max(0,A[i]-A[i-1]);
	for(int i=0;i<q;i++)res[i]=K[i]?p[R[i]]-p[L[i]]:0;
	return res;
}
