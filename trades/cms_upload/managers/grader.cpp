#include "trades.h"
#include <cassert>
#include <cstdio>
#include <vector>

int main() {
	int n, q;
	assert(2 == scanf("%d %d", &n, &q));
	std::vector<int> A(n), L(q), R(q), K(q);
	for (int i = 0; i < n; i++)
		assert(1 == scanf("%d", &A[i]));
	for (int i = 0; i < q; i++) {
		assert(3 == scanf("%d %d %d", &L[i], &R[i], &K[i]));
		L[i]--, R[i]--;
	}
	fclose(stdin);

	std::vector<long long> res = max_profits(A, L, R, K);

	if ((int)res.size() != q) {
		printf("Wrong number of answers: expected %d, found %d\n", q, (int)res.size());
		return 0;
	}
	for (int i = 0; i < q; i++)
		printf("%lld\n", res[i]);
	fclose(stdout);
	return 0;
}
