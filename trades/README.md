# trades — Best Trades Again (TPS task, CMS-ready)

* Statement: `statement/index.md` (EN), `statement/index-fa.md` (FA), PDFs `statement/statement-{en,fa}.pdf` (rebuild: `statement/build_pdf.sh`).
* Interface (IOI style, Batch + grader): `std::vector<long long> max_profits(A, L, R, K)` in `trades.cpp`, header `trades.h`.
* Limits: **2.5 s**, **512 MB**. n, q ≤ 1e5, 1 ≤ A[i] ≤ 1e6, 0 ≤ K ≤ ⌊len/2⌋ (from the original statement).
* Checker: none. The answer is a unique integer, so CMS's whitespace-insensitive *white diff* is used.
* CMS (admin-panel only) package: `cms_upload/` (tests as one `tests.zip` or as small `tests_parts/*.zip`), guide: `CMS_UPLOAD_GUIDE.md` (Persian).

## Intended solution

Work with the buy/sell formulation. For a segment-tree node and boundary states
`a, b ∈ {not holding, holding}` let `f_ab(j)` be the best profit inside the node that starts in state `a`,
ends in state `b` and makes exactly `j` buys. These are optimal values of a min-cost-flow-like LP,
hence **concave** in `j`, and

    f_ab = max over c of ( f_ac(left) ⊕ f_cb(right) )      (⊕ = (max,+) convolution = merge of slopes)

so every node is built in linear time: O(n log n) memory/time in total.

For a query we need `F(k) = max_{j ≤ k} f_00(j)` of the range. `F` is concave, so use the
**Aliens trick (WQS binary search)** on a penalty `λ ∈ [0, 10^6]` per transaction:
for fixed λ every node contributes `max_j f_ab(j) − λj` (with the smallest maximizing `j`), and the
`O(log n)` nodes of the range are combined with a 2×2 (max,+) product. Pick the smallest λ whose
optimal count is ≤ k; the answer is `value + λ·k`.

Doing this online costs `O(log V · log² n)` per query (too slow). The model does the binary searches
**offline in parallel**: in each of ~20 rounds all queries are sorted by their current λ and every node keeps a
monotone pointer into its slope array, so a node is evaluated in amortised O(1).
Small pieces (< 32 elements) at the ends of a range are handled with a direct 2-state DP, and queries with
k ≥ (number of increasing runs) are answered from prefix sums of positive differences.

Complexity: `O(n log n + (n log n + q log n) · log V)`; ~1.1 s worst case here.

## Subtasks

| # | Score | Constraint | Idea rewarded |
|---|---|---|---|
| 0 | 0 | samples | |
| 1 | 8 | K ≤ 1 | segment tree (min, max, best single trade) |
| 2 | 7 | K = ⌊len/2⌋ | unlimited trades = sum of positive differences (prefix sums) |
| 3 | 10 | n, q ≤ 200 | any polynomial DP, e.g. O(len·k) per query |
| 4 | 18 | n, q ≤ 3000 | per-query Aliens trick with linear DP, O(q·n·log V) |
| 5 | 22 | K ≤ 20 | segment tree storing the concave functions truncated to 20 buys |
| 6 | 35 | — | concave node functions + offline parallel Aliens trick |

Inclusions (IOI convention): 3 ⊇ {0}; 4 ⊇ {0, 3}; 5 ⊇ {0, 1}; 6 ⊇ everything.

## Solutions and verdicts (all verified with `tps invoke`, every line "match with expected")

| Solution | S0 | S1 | S2 | S3 | S4 | S5 | S6 | pts |
|---|---|---|---|---|---|---|---|---|
| trades-model (model) | AC | AC | AC | AC | AC | AC | AC | 100 |
| trades-online (correct, log² slower) | AC | TLE | TLE | AC | AC | TLE | TLE | 28 |
| trades-brute (O(len·k) DP) | AC | TLE | TLE | AC | TLE | TLE | TLE | 10 |
| trades-wqs-linear (subtask 4) | AC | TLE | TLE | AC | AC | TLE | TLE | 28 |
| trades-k1 (subtask 1) | WA | AC | WA | WA | WA | WA | WA | 8 |
| trades-unlimited (subtask 2) | WA | WA | AC | WA | WA | WA | WA | 7 |
| trades-smallk (subtask 5) | AC | AC | WA | WA | WA | AC | WA | 30 |
| trades-int-overflow | AC | AC | WA | AC | AC | AC | WA | 58 |
| trades-wqs-tie (val+λ·cnt bug) | AC | WA | AC | WA | WA | WA | WA | 7 |
| trades-offbyone (R exclusive) | WA | WA | WA | WA | WA | WA | WA | 0 |
| trades-greedy-runs (k best runs) | AC | TLE | TLE | WA | WA | TLE | TLE | 0 |
| trades-greedy-repeat (best trade, repeat) | WA | TLE | TLE | WA | WA | WA | WA | 0 |
| trades-hashmemo1 (unordered_map dedup) | AC | AC | AC | AC | AC | TLE | TLE | 43 |
| trades-hashmemo2 (unordered_map dedup) | AC | AC | AC | AC | AC | TLE | TLE | 43 |

## Tests

`gen/gen.cpp` (arrays: rand, zig, small, inc, dec, const, walk, dips, plat, wave; queries: rand, wide, full, short,
mixed, pref; k: rand, max, one, sat, mix, with optional cap) and `gen/gen_antihash.cpp`.
71 tests (≈34 MB raw, 14 MB zipped). Only 5 regular tests are max-size (n=q=10^5: 1-04, 2-07, 5-02, 6-01, 6-02, the wide/random ones
that separate the model from the slow solutions); the rest use n=q≤10^4 to keep the CMS upload small. Special tests:

* **anti-hash** (subtask 5, 4 tests, n=5·10^4, q=10^5): all queries distinct and their keys `(L<<40)|(R<<20)|K` resp.
  `(L(n+1)+R)(n+1)+K` are multiples of the libstdc++ `unordered_map` bucket primes 85229 (recent GCC) and 107897 (older GCC).
* **overflow / "trivial modulus"**: zig-zag 1 / 10^6 arrays give answers ≈ 5·10^9 > 2^32 > 10^9+7, so 32-bit or
  modded answers fail.
* **ties** (values in {1,2,3}): kill the classic Aliens-trick tie bug.
* **dips**: rising trends with small dips kill run-based greedies; **wide** queries maximise work for slow solutions.

## Reproduce

    tps gen
    tps invoke solution/<name>.cpp
    stress/run_stress.sh 3000 120        # model vs brute
    python3 cms_tools/make_cms_upload.py  # rebuild cms_upload/ and verify the regexes
    python3 cms_tools/check_samples.py
