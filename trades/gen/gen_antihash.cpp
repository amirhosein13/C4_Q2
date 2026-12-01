// gen_antihash n q V P variant kcap seed
// All queries are distinct and their keys are multiples of P (a libstdc++ unordered_map bucket prime).
//  variant 1: key = (L<<40)|(R<<20)|K   variant 2: key = (L*(n+1)+R)*(n+1)+K   (L,R 0-indexed)
#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
ll pw(ll b, ll e, ll m) { ll r = 1; b %= m; while (e) { if (e & 1) r = r * b % m; b = b * b % m; e >>= 1; } return r; }
int main(int argc, char* argv[]) {
	registerGen(argc, argv, 1);
	int n = atoi(argv[1]), q = atoi(argv[2]), V = atoi(argv[3]);
	ll P = atoll(argv[4]); int var = atoi(argv[5]), kc = atoi(argv[6]);
	ll mulR = var == 1 ? (1LL << 20) % P : (ll)(n + 1) % P;
	ensuref(mulR != 0, "bad P");
	ll inv = pw(mulR, P - 2, P);
	set<array<int, 3>> S;
	vector<array<int, 3>> qs;
	int tries = 0;
	while ((int)qs.size() < q) {
		ensuref(++tries < 50000000, "cannot generate");
		int L = rnd.next(0, n - 1), K = rnd.next(0, kc);
		ll base = var == 1 ? (((ll)L << 40) + K) % P : ((ll)L * (n + 1) % P * (n + 1) + K) % P;
		ll R = (P - base) % P * inv % P; // R*mulR + base == 0 (mod P)
		for (ll RR = R; RR < n; RR += P) {
			if (RR < L || K > (RR - L + 1) / 2) continue;
			array<int, 3> t = {L, (int)RR, K};
			if (S.insert(t).second) qs.push_back(t);
			break;
		}
	}
	shuffle(qs.begin(), qs.end());
	printf("%d %d\n", n, q);
	for (int i = 1; i <= n; i++) printf("%d%c", rnd.next(1, V), i == n ? '\n' : ' ');
	for (auto& t : qs) printf("%d %d %d\n", t[0] + 1, t[1] + 1, t[2]);
	return 0;
}
