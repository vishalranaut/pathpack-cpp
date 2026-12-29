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
  assert((route(4, 0, 0, 5, 0, rides, w) == std::vector<Point>{{0, 5}}));
  auto expectInvalid = [](auto fn) {
    try {
      fn();
      assert(false);
    } catch (const std::invalid_argument &) {
    }
  };
  expectInvalid([&] { route(4, -1, 3, 0, 1, rides, w); });
  expectInvalid([&] { route(4, 0, 4, 0, 1, rides, w); });
  expectInvalid([&] { route(4, 0, 3, -1, 1, rides, w); });
  expectInvalid([&] { route(4, 0, 3, 0, -1, rides, w); });
  expectInvalid([&] { route(4, 0, 3, 0, 1001, rides, w); });
  expectInvalid([&] { route(4, 0, 3, 0, 1, {}, {{0, 1, -1}}); });
  expectInvalid([&] { route(4, 0, 3, 0, 1, {{0, 1, 10, 5, 0}}, {}); });
  expectInvalid([&] { route(4, 0, 3, 0, 1, {{0, 1, 5, 10, -1}}, {}); });

  // Walking can require multiple hops. A zero-cost cycle must terminate,
  // and two connecting rides cannot be used in a single round.
  std::vector<Walk> transfers{{1, 2, 1}, {2, 3, 0}, {3, 2, 0}};
  std::vector<Ride> legs{{0, 1, 5, 8, 0}, {3, 4, 9, 13, 0}};
  assert(route(5, 0, 4, 5, 1, legs, transfers).empty());
  assert((route(5, 0, 4, 5, 2, legs, transfers) ==
          std::vector<Point>{{2, 13}}));
  legs[0].delay = 1;
  assert(route(5, 0, 4, 5, 2, legs, transfers).empty());
  return 0;
}
