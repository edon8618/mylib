# LazyLinkCutTree verification

Run from repository root; GNU C++20 for tests, C++17 for the library.

```sh
g++ -std=c++20 -O2 -Wall -Wextra tests/lazy_link_cut_tree/test.cpp -o /tmp/lazy_test
/tmp/lazy_test 100
g++ -std=c++20 -O2 tests/lazy_link_cut_tree/targeted.cpp -o /tmp/lazy_target
/tmp/lazy_target
g++ -std=c++20 -O1 -fsanitize=address,undefined tests/lazy_link_cut_tree/test.cpp -o /tmp/lazy_san
ASAN_OPTIONS=detect_leaks=0 /tmp/lazy_san 10
python3 tests/lazy_link_cut_tree/run_bench.py
```

`test.cpp`: naive BFS forest comparison, 10000 iterations per seed per monoid.
Integer sum with sign inversion; noncommutative affine composition modulo 998244353
with conjugation x -> -x (including singular affine maps). Exercises lazy updates,
all edge and vertex APIs, legacy APIs, node reuse, identity-edge materialization,
disconnected queries, and a 200000-vertex path. Assertions must remain enabled.

`targeted.cpp`: 100000 iterations comparing independent vertex/edge additions and
common scaling plus different offsets, with overwrite, cut/relink and both directions.
The affine actions have noncommutative composition. F has no equality operators.
For independent vertex/edge scaling in a user problem, store their sums separately in S.

`api_regression.cpp`: ordinary-LCT API regression with an identity-only action.

LeakSanitizer is disabled because the execution environment uses ptrace; ASan and UBSan
remain enabled. A successful sanitizer run is not a leak-check claim.

`old_LazyLinkCutTree.hpp`: exact original from repository commit
c64718ccd2586e5391177c174c448c0067be566e, for repeatable comparison.

Benchmark: N=Q=200000, seed 321, g++ -std=c++20 -O2 -DNDEBUG.
Each workload runs in a separate process, three repetitions, alternating old/new order.
Modes: 0 random recursive tree; 1 long path; 2 random tree with cut/relink;
3 mixed vertex/directional-edge values (new only).
Ordinary mix is 25% point assignments, 25% path additions, 50% path products.
Mode 2 replaces every eighth operation with cutting and relinking the same random edge;
correctness tests also change topology. Both old and new execute the same RNG stream.
CSV records construction CPU seconds, operation CPU seconds, peak process RSS in KiB,
and checksum. Comparable old/new checksums must match. Shared-host timing is variable.
RSS includes input arrays and the process runtime. No assumption of judge timings.
