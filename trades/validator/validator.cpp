#include "testlib.h"
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char* argv[]) {
	registerValidation(argc, argv);
	string g = validator.group();
	int NMAX = 100000, QMAX = 100000;
	if (g == "small") NMAX = QMAX = 200;
	if (g == "medium") NMAX = QMAX = 3000;
	if (!g.empty() && g != "samples" && g != "k1" && g != "unlimited" && g != "small" &&
	    g != "medium" && g != "k20" && g != "full")
		quitf(_fail, "unknown group '%s'", g.c_str());
	int n = inf.readInt(1, NMAX, "n");
	inf.readSpace();
	int q = inf.readInt(1, QMAX, "q");
	inf.readEoln();
	inf.readInts(n, 1, 1000000, "a");
	inf.readEoln();
	for (int i = 0; i < q; i++) {
		int l = inf.readInt(1, n, "l");
		inf.readSpace();
		int r = inf.readInt(l, n, "r");
		inf.readSpace();
		int len = r - l + 1;
		int k = inf.readInt(0, len / 2, "k");
		inf.readEoln();
		if (g == "k1") ensuref(k <= 1, "query %d: k=%d > 1", i + 1, k);
		if (g == "k20") ensuref(k <= 20, "query %d: k=%d > 20", i + 1, k);
		if (g == "unlimited") ensuref(k == len / 2, "query %d: k=%d != floor(len/2)=%d", i + 1, k, len / 2);
	}
	inf.readEof();
	return 0;
}
