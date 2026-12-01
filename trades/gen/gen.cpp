// gen n q arr V qtype ktype kcap seed
//  arr  : rand zig small inc dec const walk dips plat wave
//  qtype: rand wide full short mixed pref
//  ktype: rand max one sat mix   (kcap<0: no cap, otherwise k<=kcap)
#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;
int n, q, V;
vector<int> a;
void genArr(const string& t) {
	a.assign(n + 1, 0);
	if (t == "rand" || t == "small") for (int i = 1; i <= n; i++) a[i] = rnd.next(1, V);
	else if (t == "zig") for (int i = 1; i <= n; i++) a[i] = (i % 2) ? rnd.next(1, 3) : rnd.next(V - 2, V);
	else if (t == "inc" || t == "dec") {
		for (int i = 1; i <= n; i++) a[i] = rnd.next(1, V);
		sort(a.begin() + 1, a.end());
		if (t == "dec") reverse(a.begin() + 1, a.end());
	} else if (t == "const") for (int i = 1; i <= n; i++) a[i] = V;
	else if (t == "walk") {
		int s = max(1, V / 100), x = rnd.next(1, V);
		for (int i = 1; i <= n; i++) { x += rnd.next(-s, s); x = max(1, min(V, x)); a[i] = x; }
	} else if (t == "dips") {
		// long increasing trends broken by small dips, then a crash: kills "take k best runs" greedies
		int x = 1, step = max(2, V / 2000);
		for (int i = 1; i <= n; i++) {
			if (x > V - step || rnd.next(0, 999) == 0) x = rnd.next(1, max(1, V / 50));
			else if (rnd.next(0, 2) == 0) x = max(1, x - rnd.next(1, step / 2));
			else x = min(V, x + rnd.next(1, step));
			a[i] = x;
		}
	} else if (t == "plat") {
		int x = rnd.next(1, V);
		for (int i = 1; i <= n; i++) { if (rnd.next(0, 9) == 0) x = rnd.next(1, V); a[i] = x; }
	} else if (t == "wave") {
		double p = rnd.next(5.0, 60.0), p2 = rnd.next(200.0, 3000.0);
		for (int i = 1; i <= n; i++) {
			double v = 0.5 + 0.25 * sin(i / p * 2 * M_PI) + 0.2 * sin(i / p2 * 2 * M_PI) + rnd.next(-0.05, 0.05);
			a[i] = max(1, min(V, (int)(v * V)));
		}
	} else quitf(_fail, "bad arr type");
}
vector<int> runStart; // prefix count of increasing-run starts
int sat(int l, int r) { // number of maximal increasing runs in [l,r]
	if (l >= r) return 0;
	int c = runStart[r] - runStart[l];
	if (a[l + 1] > a[l] && l > 1 && a[l] > a[l - 1]) c++; // run started before l
	return c;
}
int main(int argc, char* argv[]) {
	registerGen(argc, argv, 1);
	n = atoi(argv[1]); q = atoi(argv[2]);
	string at = argv[3]; V = atoi(argv[4]);
	string qt = argv[5], kt = argv[6];
	int kc = atoi(argv[7]);
	genArr(at);
	runStart.assign(n + 1, 0);
	for (int i = 2; i <= n; i++) runStart[i] = runStart[i - 1] + (a[i] > a[i - 1] && (i == 2 || a[i - 1] <= a[i - 2]));
	printf("%d %d\n", n, q);
	for (int i = 1; i <= n; i++) printf("%d%c", a[i], i == n ? '\n' : ' ');
	for (int i = 0; i < q; i++) {
		string t = qt;
		if (t == "mixed") { const char* o[] = {"rand", "wide", "short", "full", "pref", "rand"}; t = o[rnd.next(0, 5)]; }
		int l, r;
		if (t == "rand") { l = rnd.next(1, n); r = rnd.next(1, n); if (l > r) swap(l, r); }
		else if (t == "wide") { int w = max(1, n / 20); l = rnd.next(1, w); r = rnd.next(max(l, n - w + 1), n); }
		else if (t == "full") { l = 1; r = n; }
		else if (t == "short") { l = rnd.next(1, n); r = min(n, l + rnd.next(0, 3)); }
		else if (t == "pref") { l = 1; r = rnd.next(1, n); }
		else quitf(_fail, "bad query type");
		int len = r - l + 1, hi = len / 2;
		if (kc >= 0) hi = min(hi, kc);
		string u = kt;
		if (u == "mix") { const char* o[] = {"rand", "max", "one", "sat", "low"}; u = o[rnd.next(0, 4)]; }
		int k;
		if (u == "rand") k = rnd.next(0, hi);
		else if (u == "max") k = hi;
		else if (u == "one") k = min(hi, rnd.next(0, 19) ? 1 : 0);
		else if (u == "low") k = rnd.next(0, min(hi, 5));
		else if (u == "sat") { int s = sat(l, r); k = max(0, min(hi, s + rnd.next(-3, 1))); }
		else quitf(_fail, "bad k type");
		printf("%d %d %d\n", l, r, k);
	}
	return 0;
}
