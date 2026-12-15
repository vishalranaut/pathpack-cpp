# pathpack-cpp

Trade arrival time against transfer count.

Search a timetable one boarding at a time. Each round reads only the preceding round’s arrival labels, then closes walking transfers by a multi-source shortest-path pass. Emit a Pareto point only when another boarding strictly improves arrival.

## Run the checks

Use G++ with C++20 on Linux with address and undefined behavior sanitizers. From the repository root run the same checks as CI.

```sh
bash verify.sh
```

## Executable example

[Source](engine.hpp) · [Full test suite](checks.cpp) · [Design decision](docs/design.md)

Compare a direct connection with a faster trip requiring a transfer. Change arrival times to test connection feasibility. The following example is the full contents of `checks.cpp`.

```cpp
#include "engine.hpp"
#include <cassert>
int main() {
  using namespace transit;
  std::vector<Ride> rides{{0, 1, 5, 9, 0}, {2, 3, 11, 14, 0}, {0, 3, 7, 25, 0}};
  std::vector<Walk> w{{1, 2, 2}, {0, 3, 60}};
  auto r = route(4, 0, 3, 0, 3, rides, w);
  assert((r == std::vector<Point>{{0, 60}, {1, 25}, {2, 14}}));
  rides[0].delay = 1;
  assert(route(4, 0, 3, 0, 3, rides, w).size() == 2);
  for (int i = 0; i < 100; i++) {
    auto a = route(4, 0, 3, i, 3, rides, w);
    assert(a.back().second == (i <= 7 ? 25 : i + 60));
  }
  assert(route(4, 0, 3, 15, 3, rides, {}).empty());
  return 0;
}
```

## Limits

One connection represents one boarding. Times are nonnegative integer minutes. Ride-through service must be represented by a single connection. The planner evaluates fixed schedules and caller-supplied delay offsets.

## Further work

Model accessibility constraints. See [contribution notes](CONTRIBUTING.md) and [license](LICENSE).
