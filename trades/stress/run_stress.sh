#!/bin/bash
# Stress test: model vs brute force on many small random tests produced by gen/gen.cpp.
# usage: ./run_stress.sh [iterations] [max_n]
set -e
T="$(cd "$(dirname "$0")/.." && pwd)"
W="$(mktemp -d)"; trap 'rm -rf "$W"' EXIT
N=${1:-3000}; NM=${2:-120}
g++ -O2 -std=gnu++17 -I"$T/gen" "$T/gen/gen.cpp" -o "$W/gen"
for s in model brute; do g++ -O2 -std=gnu++17 -I"$T/grader/cpp" "$T/grader/cpp/grader.cpp" "$T/solution/trades-$s.cpp" -o "$W/$s"; done
arrs=(rand zig small inc dec const walk dips plat wave); qts=(rand wide full short mixed pref); kts=(rand max one sat mix)
for ((i=1;i<=N;i++)); do
	n=$((RANDOM % NM + 1)); q=$((RANDOM % 60 + 1))
	a=${arrs[RANDOM % 10]}; qt=${qts[RANDOM % 6]}; kt=${kts[RANDOM % 5]}
	V=$(( (RANDOM % 3 == 0) ? (RANDOM % 4 + 2) : (RANDOM % 1000000 + 1) ))
	"$W/gen" $n $q $a $V $qt $kt -1 st$i > "$W/in"
	"$W/model" < "$W/in" > "$W/o1"; "$W/brute" < "$W/in" > "$W/o2"
	if ! cmp -s "$W/o1" "$W/o2"; then echo "MISMATCH on iteration $i: gen $n $q $a $V $qt $kt -1 st$i"; cp "$W/in" "$T/stress/failed.in"; exit 1; fi
done
echo "stress OK: $N tests"
