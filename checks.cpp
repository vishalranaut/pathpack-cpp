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
