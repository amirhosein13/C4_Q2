# Best Trades Again

You are a trader at an investment company. You have discovered that the stock you are responsible for follows an exactly repeating daily pattern: a day is divided into $n$ equal time slots, numbered from $0$ to $n-1$, and the price of the stock during slot $i$ is always $A[i]$.

You are given $q$ independent *working periods*. Working period $j$ ($0 \le j < q$) starts at slot $L[j]$ and ends at slot $R[j]$ of the same day, including both endpoints. The slots of the period, in chronological order, are $L[j], L[j]+1, \ldots, R[j]$.

During working period $j$ you may complete **at most** $K[j]$ *transactions*. A transaction consists of buying one share in some slot and selling it in a **later** slot of the same period; its profit is the selling price minus the buying price. You may hold at most one share at a time, so you must sell your current share before buying another one. You may also make no transactions at all, earning a profit of $0$.

For each working period, independently, find the maximum total profit you can earn.

## Implementation details

You should implement the following procedure:

```
std::vector<long long> max_profits(std::vector<int> A, std::vector<int> L,
                                   std::vector<int> R, std::vector<int> K)
```

* $A$: an array of length $n$, the prices of the slots.
* $L$, $R$, $K$: arrays of length $q$ describing the working periods.
* The procedure should return an array $S$ of length $q$, where $S[j]$ is the maximum total profit for working period $j$.
* This procedure is called exactly once.

Your file must be named `trades.cpp` and must include `trades.h`. Do not read from standard input or write to standard output: the grader does this.

## Example

Consider the following call:

```
max_profits([3, 1, 4, 1, 5, 9], [0, 0, 0, 1, 1, 3, 0],
            [5, 5, 5, 4, 4, 3, 5], [1, 2, 3, 1, 2, 0, 0])
```

* Period $0$: slots $0..5$, at most $1$ transaction. Buy in slot $1$ (price $1$) and sell in slot $5$ (price $9$): profit $8$.
* Period $1$: at most $2$ transactions. Buy in slot $1$, sell in slot $2$, buy in slot $3$, sell in slot $5$: profit $(4-1)+(9-1)=11$.
* Period $2$: allowing a third transaction does not help, the answer is still $11$.
* Period $3$: slots $1..4$ (prices $1, 4, 1, 5$), one transaction: $5-1=4$.
* Period $4$: same slots, two transactions: $(4-1)+(5-1)=7$.
* Periods $5$ and $6$: $K=0$, so the answer is $0$.

The procedure should return `[8, 11, 11, 4, 7, 0, 0]`.

## Constraints

* $1 \le n \le 100\,000$
* $1 \le q \le 100\,000$
* $1 \le A[i] \le 10^6$ for each $i$ such that $0 \le i < n$.
* $0 \le L[j] \le R[j] \le n-1$ for each $j$ such that $0 \le j < q$.
* $0 \le K[j] \le \lfloor (R[j]-L[j]+1)/2 \rfloor$ for each $j$ such that $0 \le j < q$.
* Time limit: 2.5 seconds. Memory limit: 512 MB.

## Subtasks

| Subtask | Score | Additional constraints |
|:-:|:-:|:--|
| 1 | 8  | $K[j] \le 1$ for each $j$ |
| 2 | 7  | $K[j] = \lfloor (R[j]-L[j]+1)/2 \rfloor$ for each $j$ |
| 3 | 10 | $n \le 200$, $q \le 200$ |
| 4 | 18 | $n \le 3\,000$, $q \le 3\,000$ |
| 5 | 22 | $K[j] \le 20$ for each $j$ |
| 6 | 35 | No additional constraints. |

## Sample grader

The sample grader reads the input in the following format:

* line $1$: $n \; q$
* line $2$: $A[0] \; A[1] \; \ldots \; A[n-1]$
* line $3+j$ ($0 \le j < q$): $l_j \; r_j \; K[j]$

Note that $l_j$ and $r_j$ are **1-based**: the grader calls `max_profits` with $L[j] = l_j - 1$ and $R[j] = r_j - 1$.

The sample grader prints $q$ lines; line $1+j$ contains the value $S[j]$ returned by `max_profits`.

### Sample input

```
6 7
3 1 4 1 5 9
1 6 1
1 6 2
1 6 3
2 5 1
2 5 2
4 4 0
1 6 0
```

### Sample output

```
8
11
11
4
7
0
0
```
